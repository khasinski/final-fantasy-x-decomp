#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ovl_globals.h"

typedef unsigned long u_long64;

typedef struct F7Particle {
    u16 h00;
    u8 b02;
    u8 pad03[5];
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    s16 h1C;
    s16 h1E;
    u_long128 v20;
} F7Particle; /* size 0x30 */

typedef struct F7Pool {
    u32 count;
    u32 cur_idx;
    u8 pad08[8];
    F7Particle ents[1];
} F7Pool;

typedef struct F7EmitEntry {
    u8 pad00[9];
    s8 b09;
    u8 pad0A[0x66];
    float f70;
    float f74;
    float f78;
    u8 pad7C[4];
} F7EmitEntry; /* size 0x80 */

typedef struct F7EmitList {
    u16 count;
    u8 pad02[0x3E];
    F7EmitEntry ents[1];
} F7EmitList;

typedef struct F7Sub {
    u8 pad00[0x30];
    float f30;
    float f34;
    u8 pad38[4];
    float f3C;
    float f40;
    float f44;
    float f48;
    float f4C;
    u8 pad50[0x72];
    u8 bC2;
    u8 bC3;
} F7Sub;

typedef struct F7Node {
    u8 pad00[0x30];
    float f30;
    float f34;
    u8 pad38[0x58];
    union {
        u_long128 q;
        float f[4];
    } v90;
} F7Node;

typedef struct F7SetupPkt {
    u_long64 dma_lo;
    u_long64 dma_hi;
    u_long64 gif_lo;
    u_long64 gif_hi;
    u32 alpha_lo;
    u32 alpha_hi;
    u_long64 alpha_reg;
    u_long128 reg30;
    u_long64 test_val;
    u_long64 test_reg;
} F7SetupPkt;

typedef struct F7VertPkt {
    union {
        u_long128 q;
        struct {
            u8 pad[12];
            u8 a;
            u8 pad2[3];
        } b;
    } rgba;
    struct {
        u32 xyz[3];
        u32 pad;
    } xyz2;
} F7VertPkt; /* size 0x20 */

typedef union {
    u8 *p;
    u32 u;
} F7Ptr; /* DEBT(TYPE): alias-set-0 union keeps pkt_cur/start from reordering past *(u32 *)start |= 0x8000 and pool->count */

typedef struct F7Buf {
    union {
        F7SetupPkt setup;
        u8 bank[2][0x800];
        u8 data[0x1020];
    } pkt;
    u32 u1020;
    u32 total_verts;
    u32 u1028;
    u32 u102C;
    u32 buf_idx;
    u32 u1034;
    u32 u1038;
    u32 u103C;
    F7Ptr pkt_start;
    F7Ptr pkt_cur;
    F7Ptr last_giftag;
    u8 pad104C[0xB4];
    union {
        u_long128 q;
        struct {
            u_long64 lo;
            u_long64 hi;
        } u64;
    } tag0;
} F7Buf;

extern u_long128 g_GsEnvInitPacket[];
extern u32 g_OpDrawStats[];

void *op_spr_alloc(s32 size);
u32 func_002DA610(s32 a0, s32 a1);
float op_random(float a0);
float op_deg_get(float *a0, float f0, float f1, float f2, float f3);
void op_gs1_transfer(void);
void op_spr_free(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        goto wait; /* DEBT(GOTO): DMA polling loop; while loop likely original */
    }
}

/* INLINE_ASM: Kick a scratchpad DMA chain on GIF channel (D2) using a preloaded 0x80000000 mask.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): retains the unused `li $3, 4` immediate alongside
 * the D2_CHCR setup and uses fixed scratch registers ($2-$5) so bank-index/vertex-count stay live in $6-$9.
 * Consumes: tag (scratchpad address of DMA tag), kseg (0x80000000 mask). */
#define D2_KICK_KSEG(tag, kseg) \
    __asm__ volatile( \
        "subu   $5, %0, %1\n\t" \
        "lui    $2, 0x1000\n\t" \
        "ori    $2, $2, 0x8000\n\t" \
        "li     $3, 4\n\t" \
        "li     $4, 0x105\n\t" \
        "sw     $0, 0x2020($2)\n\t" \
        "sw     $5, 0x2030($2)\n\t" \
        "sw     $4, 0x2000($2)" \
        : \
        : "r"(tag), "r"(kseg) \
        : "$2", "$3", "$4", "$5")

/* INLINE_ASM: Kick a scratchpad DMA chain on GIF channel (D2).
 * Evidence (docs/ASM_POLICY.md §6 rule 2): retains the unused `li $3, 4` immediate alongside
 * the D2_CHCR setup and uses fixed scratch registers ($2-$5) so total_verts stays live in $9.
 * Consumes: tag (scratchpad address of DMA tag). */
#define D2_KICK(tag) \
    __asm__ volatile( \
        "lui    $5, 0x8000\n\t" \
        "subu   $5, %0, $5\n\t" \
        "lui    $2, 0x1000\n\t" \
        "ori    $2, $2, 0x8000\n\t" \
        "li     $3, 4\n\t" \
        "li     $4, 0x105\n\t" \
        "sw     $0, 0x2020($2)\n\t" \
        "sw     $5, 0x2030($2)\n\t" \
        "sw     $4, 0x2000($2)" \
        : \
        : "r"(tag) \
        : "$2", "$3", "$4", "$5")

/* INLINE_ASM: Emit a GIF tag + projected particle vertex (RGBAQ/XYZ2) into buf->pkt_cur.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions, MMI ppacw/pextlb/pextlh,
 * 64-bit dsll/dsll32 packing, trapping `add` table-offset arithmetic, and fixed scratch registers
 * ($2, $3, $10).
 * Consumes: pt (F7Particle *), buf (F7Buf *), sin_tbl (eff_sin_t).
 * Produces: updated buf->last_giftag, GIF tag + RGBAQ/XYZ2 packet at old buf->pkt_cur,
 *           and pkt pointing to the written vertex payload (old pkt_cur + 0x10). */
#define EMIT_PARTICLE_VERT(pkt, pt, buf, sin_tbl) \
    __asm__ volatile( \
        "lw       %0, 0x1044(%2)\n\t" \
        "sw       %0, 0x1048(%2)\n\t" \
        "lh       $10, 0x1c(%1)\n\t" \
        "lq       $2, 0x1100(%2)\n\t" \
        "sq       $2, 0(%0)\n\t" \
        "addiu    %0, %0, 0x10\n\t" \
        "dsll     $2, $10, 2\n\t" \
        "andi     $2, $2, 0x3ffc\n\t" \
        "addiu    $3, $2, 0x1000\n\t" \
        "andi     $3, $3, 0x3ffc\n\t" \
        "add      $2, $2, %3\n\t" \
        "add      $3, $3, %3\n\t" \
        "lw       $2, 0($2)\n\t" \
        "lw       $3, 0($3)\n\t" \
        "ppacw    $3, $3, $2\n\t" \
        "dsll32   $3, $3, 0\n\t" \
        "qmtc2    $3, $vf30\n\t" \
        "lw       $3, 0x8(%1)\n\t" \
        "qmtc2    $3, $vf31\n\t" \
        "lw       $3, 0x10(%1)\n\t" \
        "qmtc2    $3, $vf28\n\t" \
        "vmulx.yz $vf31yz, $vf30yz, $vf31x\n\t" \
        "vmove.x  $vf31x, $vf28x\n\t" \
        "lqc2     $vf29, 0x20(%1)\n\t" \
        "vadd.xyz $vf31xyz, $vf31xyz, $vf29xyz\n\t" \
        "vmulax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddaz.xyzw ACC, $vf18, $vf31z\n\t" \
        "vmaddw.xyzw $vf31, $vf19, $vf0w\n\t" \
        "vdiv     Q, $vf0w, $vf31w\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31xyz, $vf31xyz, Q\n\t" \
        "vftoi4.xyz $vf31xyz, $vf31xyz\n\t" \
        "sqc2     $vf31, 0x10(%0)\n\t" \
        "sw       $0, 0x1c(%0)\n\t" \
        "lui      $2, 0x8080\n\t" \
        "ori      $2, $2, 0x8080\n\t" \
        "pextlb   $2, $0, $2\n\t" \
        "pextlh   $2, $0, $2\n\t" \
        "sq       $2, 0(%0)\n\t" \
        "lb       $2, 0x2(%1)\n\t" \
        "sb       $2, 0xc(%0)" \
        : "=&r"(pkt) \
        : "r"(pt), "r"(buf), "r"(sin_tbl) \
        : "$2", "$3", "$10", "memory")

void opus_orbit_particles_draw(F7Pool *pool, F7EmitList *emit, F7Sub *sub, F7Node *node_arg, void *mtx1_arg, void *mtx2_arg, s32 flag)
{
    F7Buf *buf;
    /* DEBT(REG): Keep the packet byte length and DMA tag word in a2 across both flushes. */
    register s32 diff __asm__("$6");
    /* DEBT(REG): Load pkt_cur into v0 before subtracting start. */
    register u8 *cur __asm__("$2");
    F7Particle *pt;
    s32 i;
    u32 nvert;
    u8 *start;

    buf = (F7Buf *)op_spr_alloc(0x1300);
    {
        F7SetupPkt *setup = &buf->pkt.setup;
        setup->dma_lo = 0x70000004ULL;
        setup->dma_hi = 0;
        setup->gif_lo = 0x3000000000008001ULL;
        setup->gif_hi = 0xEEEEEEEEULL;
        setup->alpha_lo = sub->bC2;
        setup->alpha_hi = sub->bC3;
        setup->alpha_reg = 0x42ULL;
        setup->reg30 = g_GsEnvInitPacket[3];
        setup->test_val = 0x3000DULL;
        setup->test_reg = 0x47ULL;
    }
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)buf | 0x80000000U));
    func_002DA610(0, 0);

    {
        void *v90p = &node_arg->v90;
        buf->tag0.u64.lo = 0x2024400000000001ULL;
        buf->tag0.u64.hi = 0x41ULL;

        __asm__ volatile("lqc2     $vf12, 0x00(%0)\n\t"
                         "lqc2     $vf13, 0x10(%0)\n\t"
                         "lqc2     $vf14, 0x20(%0)\n\t"
                         "lqc2     $vf15, 0x30(%0)\n\t"
                         "lqc2     $vf16, 0x00(%1)\n\t"
                         "lqc2     $vf17, 0x10(%1)\n\t"
                         "lqc2     $vf18, 0x20(%1)\n\t"
                         "lqc2     $vf19, 0x30(%1)\n\t"
                         "lqc2     $vf21, 0x00(%2)"
                         :
                         : "r"(mtx1_arg), "r"(mtx2_arg), "r"(v90p)
                         : "memory");
    }

    if (flag == 0) {
        F7EmitEntry *e = emit->ents;
        s32 acc = 0;

        for (i = 0; i < emit->count; e++, i++) {
            if (e->b09 != 0) {
                acc += (s32)sub->f3C;
                while (acc > 0) {
                    F7Particle *p_base = pool->ents;
                    float r;
                    u32 idx = pool->cur_idx % pool->count;

                    pt = (F7Particle *)((u8 *)p_base + idx * 48);
                    pt->f10 = e->f70 + op_random(2.0f);
                    pt->f14 = sub->f40 * (1.0f / 256.0f);
                    pt->f18 = sub->f44 * (1.0f / 4096.0f);
                    r = op_deg_get(&pt->f08, node_arg->v90.f[1], node_arg->v90.f[2], e->f74, e->f78);
                    pt->f08 = (node_arg->f30 - node_arg->f34) + op_random(2.0f);
                    pt->f0C = (sub->f48 + op_random(sub->f48 * (1.0f / 64.0f))) * (1.0f / 256.0f);
                    pt->h1C = (s16)(s32)r;
                    pt->h1E = (s16)((float)(s16)(s32)(sub->f30 + op_random(sub->f34)) * (1.0f / 256.0f));
                    pt->v20 = node_arg->v90.q;
                    /* DEBT(ORDER): Finish copying v20 before loading sub->f4C and decrementing acc. */
                    __asm__("" : : : "memory");
                    acc -= 256;
                    pool->cur_idx++;
                    pt->h00 = (u16)(s32)sub->f4C;
                }
            }
        }
    }

    __asm__ volatile("sq       $0, 0x1020(%0)\n\t"
                     "sq       $0, 0x1030(%0)"
                     :
                     : "r"(buf)
                     : "memory");

    i = 0;
    buf->pkt_start.p = (u8 *)&buf->pkt.setup.gif_lo;
    pt = pool->ents;
    buf->pkt_cur.p = (u8 *)&buf->pkt.setup.gif_lo;
    nvert = 0;

    if (pool->count != 0) {
        do {
            if (pt->h00 != 0) {
                /* DEBT(REG): Keep the packet cursor in t1 across EMIT_PARTICLE_VERT. */
                register u8 *pkt __asm__("$9");

                if (flag == 0) {
                    pt->f14 += pt->f18;
                    pt->h00--;
                    pt->f08 += pt->f0C;
                    pt->f10 += pt->f14;
                    pt->h1C += pt->h1E;
                    if (pt->h00 >= 32) {
                        pt->b02 = 128;
                    } else {
                        pt->b02 = (pt->h00 * 128) / 32;
                    }
                }

                EMIT_PARTICLE_VERT(pkt, pt, buf, eff_sin_t);
                pkt += 0x20;
                nvert++;
                buf->pkt_cur.p = pkt;
                /* DEBT(ORDER): Publish pkt_cur before the batch limit branch. */
                __asm__("");
                {
                    /* DEBT(REG): Hold the batch-limit comparison in a0. */
                    register u32 lt __asm__("$4") = ((s32)nvert < 32);
                    if (!lt) {
                        u32 idx;
                        u8 *next;

                        start = buf->last_giftag.p;
                        *(u32 *)start |= 0x8000;
                        start = buf->pkt_start.p;
                        cur = buf->pkt_cur.p;
                        diff = cur - start;
                        start -= 0x10;
                        MMI_SQ_ZERO(0, start);
                        diff = (diff / 16) + 0x70000000;
                        *(u32 *)start = diff;
                        d2_wait();
                        D2_KICK_KSEG(start, 0x80000000U);
                        idx = (buf->buf_idx + 1) & 1;
                        buf->total_verts += nvert;
                        buf->buf_idx = idx;
                        next = buf->pkt.bank[idx];
                        nvert = 0;
                        buf->pkt_cur.p = next;
                        buf->pkt_start.p = next;
                    }
                }
            }
            {
                /* DEBT(REG): Advance the particle pointer in t0 so i stays in t3. */
                register F7Particle *next_p __asm__("$8") = pt + 1;
                /* DEBT(ORDER): Prevent CSE from folding next_p back into pt. */
                __asm__("" : "+r"(next_p));
                i++;
                pt = next_p;
            }
        } while ((u32)i < pool->count);
    }

    if (nvert != 0) {
        start = buf->last_giftag.p;
        *(u32 *)start |= 0x8000;
        start = buf->pkt_start.p;
        cur = buf->pkt_cur.p;
        diff = cur - start;
        start -= 0x10;
        MMI_SQ_ZERO(0, start);
        diff = (diff / 16) + 0x70000000;
        *(u32 *)start = diff;
        d2_wait();
        D2_KICK(start);
        buf->total_verts += nvert;
    }
    {
        u32 *st = g_OpDrawStats;
        st[1] += buf->total_verts;
        st[4] += buf->total_verts;
    }
    d2_wait();
    op_gs1_transfer();
    op_spr_free(0x1300);
}
