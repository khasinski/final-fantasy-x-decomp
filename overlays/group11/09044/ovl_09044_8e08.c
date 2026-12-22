#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"

typedef unsigned long u_long64;


typedef struct F4bTri {
    u_long64 tag00;
    u8 pad08;
    s8 b09;
    u8 pad0A[6];
    u8 uv0[0x0C];
    s8 a0;
    u8 pad1D[3];
    u8 uv1[0x0C];
    s8 a1;
    u8 pad2D[3];
    u8 uv2[0x0C];
    s8 a2;
    u8 pad3D[3];
    u_long128 v0;
    u_long128 v1;
    u_long128 v2;
    u_long128 center;
} F4bTri; /* size 0x80 */

typedef struct F4bTris {
    u16 count;
    u8 pad02[0x3E];
    F4bTri ents[1];
} F4bTris;

typedef struct F4bSub {
    u8 pad00[0xC2];
    u8 bC2;
    u8 bC3;
} F4bSub;

typedef struct F4bNode {
    u8 pad00[0x30];
    float f30;
    float f34;
    u8 pad38[0x58];
    u_long128 v90;
} F4bNode;

typedef struct F4bSetupPkt {
    u_long64 dma_lo;
    u_long64 dma_hi;
    u_long64 gif_lo;
    u_long64 gif_hi;
    u32 alpha_lo;
    u32 alpha_hi;
    u_long64 alpha_reg;
} F4bSetupPkt;

typedef struct F4bTags {
    union {
        u_long128 q;
        struct {
            u_long64 lo;
            u_long64 hi;
        } u64;
    } tag0;
    u_long128 tag1;
    u_long128 tag2;
} F4bTags;

typedef struct F4bVert {
    u_long128 st;
    union {
        u_long128 q;
        struct {
            u8 pad[12];
            s8 a;
            u8 pad2[3];
        } b;
    } rgba;
    struct {
        u32 xyz[3];
        u32 pad;
    } xyz2;
} F4bVert; /* size 0x30 */

typedef struct F4bTriPkt {
    u_long64 tex0_val;
    u_long64 tex0_reg;
    u_long128 tag2;
    F4bVert v[3];
} F4bTriPkt; /* size 0xB0 */

typedef union {
    u8 *p;
    u32 u;
} F4bPtr; /* DEBT(TYPE): alias-set-0 union keeps pkt_cur/start from reordering past *(u32 *)r8 |= 0x8000 and preserves $9 reg */

typedef struct F4bBuf {
    union {
        F4bSetupPkt setup;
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
    F4bPtr pkt_start;
    F4bPtr pkt_cur;
    F4bPtr last_giftag;
    u8 pad104C[0xB4];
    F4bTags tags;
    u8 pad1130[0xD0];
    float f1200;
    float f1204;
    float f1208;
    u32 pad120C;
    u_long128 v1210;
    u8 pad1220[0x60];
    float d0[4];
    float d1[4];
    float d2[4];
} F4bBuf;

extern u_long128 g_GsEnvInitPacket[];
extern u_long128 g_OpMdGsEnvPacket[];
extern u32 g_OpDrawStats[];

void *op_spr_alloc(s32 size);
u32 func_002DA610(s32 a0, s32 a1);
void op_mul_m(void *dst, void *a, void *b);
void op_gs1_transfer(void);
void op_spr_free(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        goto wait; /* DEBT(GOTO): DMA polling loop; while loop likely original */
    }
}

/* INLINE_ASM: Kick a scratchpad DMA chain on GIF channel (D2).
 * Evidence (docs/ASM_POLICY.md §6 rule 2): retains the unused `li $3, 4`
 * immediate alongside the D2_CHCR setup and uses fixed scratch registers
 * ($2-$5) so surrounding bank-index/vertex-count temporaries stay live in $6-$7.
 * Consumes: tag (scratchpad address of the DMA chain tag). */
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

void opus_subdiv_mesh_draw(F4bTris *tris, F4bSub *sub_arg, F4bNode *node, void *mtx0_arg, void *mtx1_arg, void *mtx2_arg)
{
    F4bSub *sub = sub_arg;
    void *mtx1 = mtx1_arg;
    void *mtx2 = mtx2_arg;
    F4bBuf *buf;
    u_long128 *t_ce0;
    u_long128 *t_d90;
    F4bBuf *buf2;
    register u8 *r2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
    register s32 r6 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u8 *r8 __asm__("$8"); /* DEBT(REG): pin to match ee-gcc allocation */
    register F4bPtr r9 __asm__("$9"); /* DEBT(REG): pin to match ee-gcc allocation */
    register s32 a2v __asm__("$11"); /* DEBT(REG): pin to match ee-gcc allocation */

    buf = (F4bBuf *)op_spr_alloc(0x1300);
    {
        F4bSetupPkt *setup = &buf->pkt.setup;
        setup->dma_lo = 0x70000002ULL;
        setup->dma_hi = 0;
        setup->gif_lo = 0x1000000000008001ULL;
        setup->gif_hi = 0xEEEEEEEEULL;
        t_ce0 = g_GsEnvInitPacket;
        t_d90 = g_OpMdGsEnvPacket;
        buf2 = buf;
        setup->alpha_lo = sub->bC2;
        setup->alpha_hi = sub->bC3;
        setup->alpha_reg = 0x42ULL;
    }
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)buf | 0x80000000U));
    func_002DA610(0, 0);

    {
        u_long128 q3 = t_ce0[3];
        u8 *p1100 = (u8 *)&buf->tags;
        register u_long64 tag_lo __asm__("$2") = 0xB02DC00000000001ULL; /* DEBT(REG): keep tag_lo in $2 before jal */
        register u_long64 tag_hi __asm__("$7") = 0x0412412412EEULL; /* DEBT(REG): keep tag_hi in $7 before jal */
        *(u_long128 *)(p1100 + 0x10) = q3;
        *(u_long64 *)&buf->tags.tag0.u64.lo = tag_lo;
        *(u_long64 *)(p1100 + 8) = tag_hi;
        *(u_long128 *)(p1100 + 0x20) = t_d90[3];
    }
    op_mul_m(buf, mtx2, mtx1);
    __asm__ volatile("lqc2     $vf12, 0x00(%0)\n"
                     "lqc2     $vf13, 0x10(%0)\n"
                     "lqc2     $vf14, 0x20(%0)\n"
                     "lqc2     $vf15, 0x30(%0)\n"
                     "lqc2     $vf16, 0x00(%1)\n"
                     "lqc2     $vf17, 0x10(%1)\n"
                     "lqc2     $vf18, 0x20(%1)\n"
                     "lqc2     $vf19, 0x30(%1)\n"
                     "lqc2     $vf20, 0x1200(%1)\n"
                     "lqc2     $vf21, 0x00(%2)"
                     :
                     : "r"(mtx0_arg), "r"(buf2), "r"(&node->v90)
                     : "memory");

    buf->f1200 = node->f30;
    {
        float diff = node->f30 - node->f34;
        if (diff < 0.0f) {
            diff = 0.0f;
        }
        buf->f1204 = diff;
    }
    if (node->f34 >= 0.1f) {
        buf->f1208 = 128.0f / node->f34;
    } else {
        buf->f1208 = 0.0f;
    }
    buf->v1210 = node->v90;

    __asm__ volatile("sq       $0, 0x1020(%0)\n"
                     "sq       $0, 0x1030(%0)"
                     :
                     : "r"(buf)
                     : "memory");

    {
        register u32 ir __asm__("$14"); /* DEBT(REG): pin to match ee-gcc loop allocation */
        register F4bTri *tr __asm__("$12"); /* DEBT(REG): pin to match ee-gcc loop allocation */
        u32 nvert_r;
        u8 *p10 = (u8 *)&buf->pkt.setup.gif_lo;

        *(u8 **)&buf->pkt_start.p = p10;
        ir = 0;
        tr = tris->ents;
        *(u8 **)&buf->pkt_cur.p = p10;
        nvert_r = 0;
        if (tris->count != 0) {
            do {
                register F4bTri *next_tr __asm__("$10"); /* DEBT(REG): pin to match ee-gcc allocation */
                u32 tri_cnt;

                __asm__ volatile("move     $4, $0\n"
                             "lqc2     $vf24, 0x40(%0)\n"
                             "vsub.xyz $vf24xyz, $vf24xyz, $vf21xyz\n"
                             "vmul.xyz $vf24xyz, $vf24xyz, $vf24xyz\n"
                             "vaddy.z  $vf24z, $vf24z, $vf24y\n"
                             "vsqrt    Q, $vf24z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf24x, $vf0x, Q\n"
                             "sqc2     $vf24, 0x1280(%1)\n"
                             "lqc2     $vf25, 0x50(%0)\n"
                             "vsub.xyz $vf25xyz, $vf25xyz, $vf21xyz\n"
                             "vmul.xyz $vf25xyz, $vf25xyz, $vf25xyz\n"
                             "vaddy.z  $vf25z, $vf25z, $vf25y\n"
                             "vsqrt    Q, $vf25z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf25x, $vf0x, Q\n"
                             "sqc2     $vf25, 0x1290(%1)\n"
                             "lqc2     $vf26, 0x60(%0)\n"
                             "vsub.xyz $vf26xyz, $vf26xyz, $vf21xyz\n"
                             "vmul.xyz $vf26xyz, $vf26xyz, $vf26xyz\n"
                             "vaddy.z  $vf26z, $vf26z, $vf26y\n"
                             "vsqrt    Q, $vf26z\n"
                             "vwaitq\n"
                             "vaddq.x  $vf26x, $vf0x, Q\n"
                             "sqc2     $vf26, 0x12A0(%1)"
                             :
                             : "r"(tr), "r"(buf)
                             : "$4", "memory");

            {
                register float r0 __asm__("$f0") = buf->f1200; /* DEBT(REG): pin to match ee-gcc FPU allocation */
                float r1 = buf->f1204;
                float sc = buf->f1208;
                float d0, d1, d2;

                tr->b09 = 0;

                d0 = buf->d0[0];
                if (d0 >= r0) {
                    d0 = 0.0f;
                } else if (d0 <= r1) {
                    d0 = 128.0f;
                } else {
                    d0 = r0 - d0;
                    tr->b09 = 1;
                    d0 *= sc;
                }
                tr->a0 = (s8)(s32)d0;

                d1 = buf->d1[0];
                if (d1 >= r0) {
                    d1 = 0.0f;
                } else if (d1 <= r1) {
                    d1 = 128.0f;
                } else {
                    d1 = r0 - d1;
                    tr->b09 = 1;
                    d1 *= sc;
                }
                tr->a1 = (s8)(s32)d1;

                d2 = buf->d2[0];
                if (d2 >= r0) {
                    d2 = 0.0f;
                } else if (d2 <= r1) {
                    d2 = 128.0f;
                } else {
                    d2 = r0 - d2;
                    tr->b09 = 1;
                    d2 *= sc;
                }
                a2v = (s32)d2;
                tr->a2 = (s8)a2v;
            }

            {
                __asm__ volatile("lw       %0, 0x1044(%2)\n"
                                 "sw       %0, 0x1048(%2)\n"
                                 "lq       $2, 0x1100(%2)\n"
                                 "sq       $2, 0(%0)\n"
                                 "addiu    %0, %0, 0x10\n"
                                 "lqc2     $vf24, 0x40(%1)\n"
                                 "lqc2     $vf25, 0x50(%1)\n"
                                 "lqc2     $vf26, 0x60(%1)\n"
                                 "vmulax.xyzw ACC, $vf16, $vf24x\n"
                                 "vmadday.xyzw ACC, $vf17, $vf24y\n"
                                 "vmaddaz.xyzw ACC, $vf18, $vf24z\n"
                                 "vmaddw.xyzw $vf24, $vf19, $vf0w\n"
                                 "vdiv     Q, $vf0w, $vf24w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz $vf24xyz, $vf24xyz, Q\n"
                                 "vmulq.w  $vf24w, $vf0w, Q\n"
                                 "vmulax.xyzw ACC, $vf16, $vf25x\n"
                                 "vmadday.xyzw ACC, $vf17, $vf25y\n"
                                 "vmaddaz.xyzw ACC, $vf18, $vf25z\n"
                                 "vmaddw.xyzw $vf25, $vf19, $vf0w\n"
                                 "vdiv     Q, $vf0w, $vf25w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz $vf25xyz, $vf25xyz, Q\n"
                                 "vmulq.w  $vf25w, $vf0w, Q\n"
                                 "vmulax.xyzw ACC, $vf16, $vf26x\n"
                                 "vmadday.xyzw ACC, $vf17, $vf26y\n"
                                 "vmaddaz.xyzw ACC, $vf18, $vf26z\n"
                                 "vmaddw.xyzw $vf26, $vf19, $vf0w\n"
                                 "vdiv     Q, $vf0w, $vf26w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz $vf26xyz, $vf26xyz, Q\n"
                                 "vmulq.w  $vf26w, $vf0w, Q\n"
                                 "vftoi4.xyz $vf24xyz, $vf24xyz\n"
                                 "vftoi4.xyz $vf25xyz, $vf25xyz\n"
                                 "vftoi4.xyz $vf26xyz, $vf26xyz\n"
                                 "sqc2     $vf24, 0x40(%0)\n"
                                 "sqc2     $vf25, 0x70(%0)\n"
                                 "sqc2     $vf26, 0xA0(%0)\n"
                                 "sw       $0, 0x4C(%0)\n"
                                 "sw       $0, 0x7C(%0)\n"
                                 "sw       $0, 0xAC(%0)\n"
                                 "lqc2     $vf28, 0x10(%1)\n"
                                 "lqc2     $vf29, 0x20(%1)\n"
                                 "lqc2     $vf30, 0x30(%1)\n"
                                 "vmulw.xyz $vf28xyz, $vf28xyz, $vf24w\n"
                                 "vmulw.xyz $vf29xyz, $vf29xyz, $vf25w\n"
                                 "vmulw.xyz $vf30xyz, $vf30xyz, $vf26w\n"
                                 "sqc2     $vf28, 0x20(%0)\n"
                                 "sqc2     $vf29, 0x50(%0)\n"
                                 "sqc2     $vf30, 0x80(%0)\n"
                                 "ld       $2, 0(%1)\n"
                                 "sd       $2, 0(%0)\n"
                                 "li       $2, 6\n"
                                 "sd       $2, 8(%0)\n"
                                 "lq       $3, 0x1120(%2)\n"
                                 "sq       $3, 0x10(%0)\n"
                                 "lui      $2, 0x8080\n"
                                 "ori      $2, $2, 0x8080\n"
                                 "pextlb   $2, $0, $2\n"
                                 "pextlh   $2, $0, $2\n"
                                 "sq       $2, 0x30(%0)\n"
                                 "sq       $2, 0x60(%0)\n"
                                 "sq       $2, 0x90(%0)\n"
                                 "lb       $2, 0x1C(%1)\n"
                                 "lb       $3, 0x2C(%1)\n"
                                 "lb       $4, 0x3C(%1)\n"
                                 "sb       $2, 0x3C(%0)\n"
                                 "sb       $3, 0x6C(%0)\n"
                                 "sb       $4, 0x9C(%0)"
                                 : "=&r"(r9)
                                 : "r"(tr), "r"(buf)
                                 : "$2", "$3", "$4", "memory");
                r9.p += 0xB0;
                nvert_r++;
                buf->pkt_cur.p = r9.p;
            }

            __asm__(""); /* DEBT(ORDER): publish pkt_cur before batch limit branch */
            a2v = ((s32)nvert_r < 8);
            if (!a2v) {
                u32 idx;
                u8 *next;

                r8 = buf->last_giftag.p;
                *(u32 *)r8 |= 0x8000;
                r8 = buf->pkt_start.p;
                r2 = buf->pkt_cur.p;
                r6 = r2 - r8;
                __asm__(""); /* DEBT(ORDER): compute diff before decrementing start */
                r8 -= 0x10;
                MMI_SQ_ZERO(0, r8);
                next_tr = tr + 1;
                r9.u = ir + 1;
                r6 = (r6 / 16) + 0x70000000;
                *(u32 *)r8 = (u32)r6;
                tri_cnt = tris->count;

                d2_wait();
                D2_KICK(r8);
                idx = (buf->buf_idx + 1) & 1;
                buf->total_verts += nvert_r;
                buf->buf_idx = idx;
                next = buf->pkt.bank[idx];
                nvert_r = 0;
                buf->pkt_cur.p = next;
                buf->pkt_start.p = next;
            } else {
                next_tr = tr + 1;
                r9.u = ir + 1;
                tri_cnt = tris->count;
            }
            ir = r9.u;
            tr = next_tr;
            if ((s32)ir < (s32)tri_cnt) {
                continue;
            }
            break;
        } while (1);
        }

        if (nvert_r != 0) {
            r8 = buf->last_giftag.p;
            *(u32 *)r8 |= 0x8000;
            r8 = buf->pkt_start.p;
            r2 = buf->pkt_cur.p;
            r6 = r2 - r8;
            __asm__(""); /* DEBT(ORDER): compute diff before decrementing start */
            r8 -= 0x10;
            MMI_SQ_ZERO(0, r8);
            r6 = (r6 / 16) + 0x70000000;
            *(u32 *)r8 = (u32)r6;
            d2_wait();
            D2_KICK(r8);
            buf->total_verts += nvert_r;
        }
        g_OpDrawStats[1] += buf->total_verts;
        g_OpDrawStats[4] += buf->total_verts;
    }

    d2_wait();
    op_gs1_transfer();
    op_spr_free(0x1300);
}
