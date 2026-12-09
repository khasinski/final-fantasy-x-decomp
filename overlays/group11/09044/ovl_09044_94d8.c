#include "common.h"
#include "vu0.h"

typedef unsigned long u_long64;

typedef struct DmaChanRegs {
    u8 pad0000[0x2000];
    u32 chcr;
    u8 pad2004[0x1C];
    u32 qwc;
    u8 pad2024[0xC];
    u32 tadr;
} DmaChanRegs;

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

typedef struct F7Buf {
    u8 data[0x1020];
    u32 u1020;
    u32 total_verts;
    u32 u1028;
    u32 u102C;
    u32 buf_idx;
    u32 u1034;
    u32 u1038;
    u32 u103C;
    u32 pkt_start;
    u32 pkt_cur;
    u32 last_giftag;
    u8 pad104C[0xB4];
    u_long128 tag0;
} F7Buf;

extern u_long128 D_006F2CE0[];
extern u32 D_003F395C;
extern float D_004F4610[];
extern u32 D_006F2E60[];

void *func_002B3888(s32 size);
u32 func_002DA610(s32 a0, s32 a1);
void func_002DBA28(u32 a0, u32 a1);
float func_002B3DB0(float a0);
float func_002B6190(float *a0, float f0, float f1, float f2, float f3);
void func_002B21E8(void);
void func_002B39C0(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) {
        goto wait;
    }
}

static inline void d2_wait_ptr(volatile u32 *chcr)
{
wait:
    if (*chcr & 0x100) {
        goto wait;
    }
}

static inline void d2_kick_kseg(void *tag, u32 kseg)
{
    /* DEBT(REG): Pass the translated tag address in a1 to the TADR store. */
    register u32 tadr __asm__("$5") = (u32)tag - kseg;
    /* DEBT(REG): Keep the DMA channel base in v0 for all three register stores. */
    register volatile DmaChanRegs *dma __asm__("$2");
    u32 dummy;
    u32 chcr;
    /* DEBT(ORDER): Materialize TADR before the uncached channel base. */
    __asm__ volatile("" : "+r"(tadr));
    dma = (volatile DmaChanRegs *)0x10008000;
    /* DEBT(ORDER): Materialize the DMA base before the control literals. */
    __asm__ volatile("" : "+r"(dma));
    dummy = 4;
    chcr = 0x105;
    /* DEBT(FAKE): Reproduce the unused literal 4 loaded alongside the DMA start command. */
    __asm__ volatile("" : "+r"(dummy), "+r"(chcr));
    dma->qwc = 0;
    dma->tadr = tadr;
    dma->chcr = chcr;
}

static inline void d2_kick(void *tag)
{
    d2_kick_kseg(tag, 0x80000000U);
}

void func_01B094D8(F7Pool *pool_arg, F7EmitList *emit, F7Sub *sub, F7Node *node_arg, void *mtx1_arg, void *mtx2_arg, s32 flag)
{
    /* DEBT(REG): Preserve the pool across the randomization calls and bank submissions. */
    register F7Pool *pool __asm__("$23") = pool_arg;
    /* DEBT(REG): Keep the emission origin across the initialization callbacks. */
    register F7Node *node __asm__("$21") = node_arg;
    void *mtx1 = mtx1_arg;
    /* DEBT(REG): Preserve the second matrix through the setup packet submission. */
    register void *mtx2 __asm__("$16") = mtx2_arg;
    F7Buf *buf;
    F7Particle *p;
    u32 i;
    s32 nvert;

    buf = (F7Buf *)func_002B3888(0x1300);
    *(u_long64 *)((u8 *)buf + 0x00) = 0x70000004ULL;
    *(u_long64 *)((u8 *)buf + 0x08) = 0;
    *(u_long64 *)((u8 *)buf + 0x10) = 0x3000000000008001ULL;
    *(u_long64 *)((u8 *)buf + 0x18) = 0xEEEEEEEEULL;
    *(u32 *)((u8 *)buf + 0x20) = sub->bC2;
    *(u32 *)((u8 *)buf + 0x24) = sub->bC3;
    *(u_long64 *)((u8 *)buf + 0x28) = 0x42ULL;
    *(u_long128 *)((u8 *)buf + 0x30) = D_006F2CE0[3];
    *(u_long64 *)((u8 *)buf + 0x40) = 0x3000DULL;
    *(u_long64 *)((u8 *)buf + 0x48) = 0x47ULL;
    {
        /* DEBT(REG): Keep the GIF wait return in v0 while preparing the DMA address. */
        register u32 d0 __asm__("$2") = func_002DA610(0, 0);
        u32 a1_hi = 0x80000000;
        u32 a0_arg = D_003F395C;
        /* DEBT(ORDER): Form the DMA address mask after the wait returns. */
        __asm__ volatile("" : "+r"(a1_hi) : "r"(d0));
        func_002DBA28(a0_arg, (u32)buf | a1_hi);
    }
    func_002DA610(0, 0);

    {
        u_long64 t_lo = 0x2024400000000001ULL;
        u_long64 t_hi = 0x41ULL;
        /* DEBT(REG): Use v0 for the origin vector passed to the VU load. */
        register void *v90p __asm__("$2");
        /* DEBT(ORDER): Materialize both halves of the setup GIF tag before storing either half. */
        __asm__ volatile("" : "+r"(t_lo), "+r"(t_hi));
        *(u_long64 *)((u8 *)buf + 0x1100) = t_lo;
        v90p = &node->v90;
        /* DEBT(ORDER): Form the origin vector address before storing the register descriptor. */
        __asm__ volatile("" : "+r"(v90p));
        *(u_long64 *)((u8 *)buf + 0x1108) = t_hi;

        VU0_LQC2(12, 0x00, mtx1);
        VU0_LQC2(13, 0x10, mtx1);
        VU0_LQC2(14, 0x20, mtx1);
        VU0_LQC2(15, 0x30, mtx1);
        VU0_LQC2(16, 0x00, mtx2);
        VU0_LQC2(17, 0x10, mtx2);
        VU0_LQC2(18, 0x20, mtx2);
        VU0_LQC2(19, 0x30, mtx2);
        VU0_LQC2(21, 0x00, v90p);
    }

    if (flag == 0) {
        u32 em_cnt = emit->count;
        s32 acc = 0;
        /* DEBT(REG): Use t3 for the emission index compared with the list count. */
        register s32 ei __asm__("$11") = 0;

        /* DEBT(ORDER): Initialize the emission index before testing the list count. */
        __asm__ volatile("" : "+r"(ei));
        if (em_cnt != 0) {
            /* DEBT(REG): Keep the active emitter address across calls to the random-number routines. */
            register F7EmitEntry *e __asm__("$17") = emit->ents;
            do {
                /* DEBT(REG): Preserve the next emitter address across particle creation. */
                register F7EmitEntry *next_e __asm__("$22");
                /* DEBT(REG): Preserve the next emitter index across particle creation. */
                register s32 next_ei __asm__("$20");
                if (e->b09 != 0) {
                    acc += (s32)sub->f3C;
                    if (acc > 0) {
                        next_ei = ei + 1;
                        next_e = e + 1;
                        /* DEBT(ORDER): Compute the successor before entering the particle allocation loop. */
                        __asm__ volatile("" : "+r"(next_ei), "+r"(next_e));
                        do {
                            F7Particle *p_base = pool->ents;
                            /* DEBT(REG): Use a1 for the particle stride in the ring address calculation. */
                            register u32 stride __asm__("$5") = 48;
                            /* DEBT(REG): Use a0 for the ring index before multiplication by the particle stride. */
                            register u32 rem __asm__("$4") = pool->cur_idx % pool->count;
                            /* DEBT(REG): Keep the jitter range in a saved float register across both random draws. */
                            register float f2 __asm__("$f20") = 2.0f;
                            /* DEBT(REG): Keep the fixed-point scale across per-particle callbacks. */
                            register float f256 __asm__("$f22") = 1.0f / 256.0f;
                            F7Particle *pt;
                            float r;

                            /* DEBT(ORDER): Take the remainder before computing the particle address. */
                            __asm__("" : "+r"(rem));
                            pt = (F7Particle *)((u8 *)p_base + rem * stride);
                            pt->f10 = e->f70 + func_002B3DB0(f2);
                            pt->f14 = sub->f40 * f256;
                            pt->f18 = sub->f44 * (1.0f / 4096.0f);
                            r = func_002B6190(&pt->f08, node->v90.f[1], node->v90.f[2], e->f74, e->f78);
                            pt->f08 = (node->f30 - node->f34) + func_002B3DB0(f2);
                            pt->f0C = (sub->f48 + func_002B3DB0(sub->f48 * (1.0f / 64.0f))) * f256;
                            pt->h1C = (s16)(s32)r;
                            pt->h1E = (s16)((float)(s16)(s32)(sub->f30 + func_002B3DB0(sub->f34)) * f256);
                            pt->v20 = node->v90.q;
                            /* DEBT(ORDER): Initialize the origin before decrementing the emission accumulator. */
                            __asm__ volatile("" : "+r"(acc) : : "memory");
                            acc -= 256;
                            pool->cur_idx++;
                            pt->h00 = (u16)(s32)sub->f4C;
                        } while (acc > 0);
                        em_cnt = emit->count;
                        goto next_emit;
                    }
                }
                next_e = e + 1;
                next_ei = ei + 1;
                /* DEBT(ORDER): Advance the emitter pointer and index before joining the loop back edge. */
                __asm__ volatile("" : "+r"(next_ei), "+r"(next_e));
            next_emit:
                ei = next_ei;
                e = next_e;
            } while (ei < (s32)em_cnt);
        }
    }

    MMI_SQ_ZERO(0x1020, buf);
    MMI_SQ_ZERO(0x1030, buf);

    {
        /* DEBT(REG): Use t3 as the index compared with the pool count. */
        register u32 ir __asm__("$11") = 0;
        /* DEBT(REG): Hold the active particle across the packet generation and bank flush paths. */
        register F7Particle *pr __asm__("$16");
        /* DEBT(REG): Keep the accepted vertex count in t4 across DMA polling. */
        register u32 nvert_r __asm__("$12");

        {
            buf->pkt_cur = (u32)((u8 *)buf + 0x10);
            /* DEBT(ORDER): Publish the packet cursor before fetching the particle base. */
            __asm__ volatile("" : : : "memory");
            pr = pool->ents;
            /* DEBT(ORDER): Fetch the particle base before publishing the bank start. */
            __asm__ volatile("" : "+r"(pr) : : "memory");
            buf->pkt_start = (u32)((u8 *)buf + 0x10);
        }
        nvert_r = 0;
        if (pool->count != 0) {
            float *sin_tbl = D_004F4610;
            /* DEBT(REG): Keep the maximum intensity live across the particle loop. */
            register u32 c128 __asm__("$19") = 128;
            /* DEBT(REG): Keep the signed packet-length comparison constant live across bank submissions. */
            register s32 neg1 __asm__("$17") = -1;
            /* DEBT(REG): Preserve the DMA tag type across bank submissions. */
            register u32 tag_hi __asm__("$15") = 0x70000000;
            volatile u32 *d2_chcr = (volatile u32 *)0x1000A000;
            /* DEBT(REG): Keep the address translation constant across all full-bank submissions. */
            register u32 kseg __asm__("$14") = 0x80000000U;
            /* DEBT(ORDER): Prepare the sine table and scalar constants before entering the loop. */
            __asm__ volatile("" : "+r"(sin_tbl), "+r"(c128), "+r"(neg1));
            /* DEBT(ORDER): Prepare the DMA address and control constants before entering the loop. */
            __asm__ volatile("" : "+r"(tag_hi), "+r"(d2_chcr), "+r"(kseg));

            do {
                if (pr->h00 != 0) {
                    /* DEBT(REG): Advance the packet output cursor in t1 across the coordinate stores. */
                    register u8 *t1 __asm__("$9");
                    /* DEBT(REG): Keep the particle angle in t2 before its table lookup. */
                    register s32 ang __asm__("$10");
                    /* DEBT(REG): Load the sine table word into v0 for the packed VU transfer. */
                    register u32 v0 __asm__("$2");
                    /* DEBT(REG): Load the quarter-turn table word into v1 for the packed VU transfer. */
                    register u32 v1 __asm__("$3");
                    /* DEBT(REG): Pack the sine and cosine lanes in v1 before transferring them to the VU. */
                    register u_long64 sc __asm__("$3");
                    u_long128 qcol;
                    /* DEBT(REG): Load the particle alpha through v0 before storing it in the packet. */
                    register s32 b02 __asm__("$2");
                    s32 fl = flag;
                    /* DEBT(ORDER): Test the update flag before changing particle age. */
                    __asm__ volatile("" : "+r"(fl));

                    if (fl == 0) {
                        pr->f14 += pr->f18;
                        pr->h00--;
                        pr->f08 += pr->f0C;
                        pr->f10 += pr->f14;
                        pr->h1C += pr->h1E;
                        if (pr->h00 >= 32) {
                            pr->b02 = c128;
                        } else {
                            pr->b02 = (pr->h00 * 128) / 32;
                        }
                    }

                    /* DEBT(ORDER): Finish particle updates before reading the scratch packet cursor. */
                    __asm__ volatile("" : : : "memory");
                    t1 = (u8 *)buf->pkt_cur;
                    buf->last_giftag = (u32)t1;
                    ang = pr->h1C;
                    /* DEBT(ORDER): Read the angle before copying the GIF tag. */
                    __asm__ volatile("" : "+r"(ang) : : "memory");
                    *(u_long128 *)t1 = buf->tag0;
                    /* DEBT(ORDER): Write the template before advancing the packet cursor. */
                    __asm__ volatile("" : "+r"(t1) : : "memory");
                    t1 += 0x10;

                    /* DEBT(FAKE): Select the retail 64-bit shift when converting an angle into a sine-table offset. */
                    __asm__ volatile("dsll %0, %1, 2" : "=r"(v0) : "r"(ang));
                    v0 &= 0x3FFC;
                    v1 = (v0 + 0x1000) & 0x3FFC;
                    /* DEBT(FAKE): Select the retail signed word add for the sine-table address. */
                    MMI_OP3("add", v0, v0, sin_tbl);
                    /* DEBT(FAKE): Select the retail signed word add for the sine-table address. */
                    MMI_OP3("add", v1, v1, sin_tbl);
                    v0 = *(u32 *)v0;
                    v1 = *(u32 *)v1;
                    MMI_OP3("ppacw", sc, v1, v0);
                    sc <<= 32;
                    VU0_QMTC2(30, sc);
                    v1 = *(u32 *)&pr->f08;
                    VU0_QMTC2(31, v1);
                    v1 = *(u32 *)&pr->f10;
                    VU0_QMTC2(28, v1);
                    VU0_OP("vmulx.yz $vf31yz, $vf30yz, $vf31x");
                    VU0_OP("vmove.x $vf31x, $vf28x");
                    VU0_LQC2(29, 0x20, pr);
                    VU0_OP("vadd.xyz $vf31xyz, $vf31xyz, $vf29xyz");
                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf31x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf31y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf31z");
                    VU0_OP("vmaddw.xyzw $vf31, $vf19, $vf0w");
                    VU0_OP("vdiv Q, $vf0w, $vf31w");
                    VU0_OP("vwaitq");
                    VU0_OP("vmulq.xyz $vf31xyz, $vf31xyz, Q");
                    VU0_OP("vftoi4.xyz $vf31xyz, $vf31xyz");
                    VU0_SQC2(31, 0x10, t1);
                    *(u32 *)(t1 + 0x1C) = 0;
                    /* DEBT(ORDER): Store XYZ and clear its last lane before emitting color. */
                    __asm__ volatile("" : : : "memory");

                    v0 = 0x80808080;
                    MMI_OP2Z("pextlb", qcol, v0);
                    MMI_OP2Z("pextlh", qcol, qcol);
                    *(u_long128 *)t1 = qcol;
                    b02 = *(s8 *)&pr->b02;
                    /* DEBT(ORDER): Read the signed alpha byte before overwriting the packed alpha. */
                    __asm__ volatile("" : "+r"(b02));
                    t1[0x0C] = b02;
                    t1 += 0x20;
                    /* DEBT(ORDER): Form the next packet address before updating the scratch cursor. */
                    __asm__ volatile("" : "+r"(t1));
                    nvert_r++;
                    buf->pkt_cur = (u32)t1;
                    /* DEBT(ORDER): Publish the cursor before testing whether the bank is full. */
                    __asm__ volatile("" : : : "memory");

                    {
                        /* DEBT(REG): Branch on the 32-particle bank limit using a0. */
                        register s32 lt32 __asm__("$4") = ((s32)nvert_r < 32);
                        if (!lt32) {
                            /* DEBT(REG): Use a3 for the full-bank DMA header address. */
                            register u8 *start __asm__("$7");
                            /* DEBT(REG): Load the packet end in v0 before computing its byte size. */
                            register u8 *cur __asm__("$2");
                            /* DEBT(REG): Compute the signed packet byte length in a2. */
                            register s32 diff __asm__("$6");
                            /* DEBT(REG): Prepare the full-bank quadword count in v1. */
                            register s32 qwc __asm__("$3");
                            /* DEBT(REG): Toggle the packet bank index in a2 after submission. */
                            register u32 idx __asm__("$6");
                            u32 tot;

                            start = (u8 *)buf->last_giftag;
                            *(u32 *)start |= 0x8000;
                            start = (u8 *)buf->pkt_start;
                            cur = (u8 *)buf->pkt_cur;
                            diff = cur - start;
                            /* DEBT(ORDER): Calculate the byte length before clearing the DMA header. */
                            __asm__ volatile("" : "+r"(diff));
                            start -= 0x10;
                            MMI_SQ_ZERO(0, start);
                            qwc = diff + 15;
                            if (diff > neg1) {
                                qwc = diff;
                            }
                            {
                                /* DEBT(REG): Write the assembled full-bank DMA tag from a2. */
                                register u32 tagw __asm__("$6") = (qwc >> 4) + tag_hi;
                                *(u32 *)start = tagw;
                            }
                            idx = buf->buf_idx;
                            tot = buf->total_verts;
                        wait_in:
                            if (*d2_chcr & 0x100) {
                                goto wait_in;
                            }
                            d2_kick_kseg(start, kseg);
                            /* DEBT(ORDER): Preserve the bank index and total through the DMA kick. */
                            __asm__ volatile("" : "+r"(idx), "+r"(tot));
                            idx = (idx + 1) & 1;
                            {
                                /* DEBT(REG): Accumulate the new full-bank total in v1. */
                                register u32 new_tot __asm__("$3") = tot + nvert_r;
                                buf->total_verts = new_tot;
                            }
                            buf->buf_idx = idx;
                            {
                                register u32 next = (u32)((u8 *)buf + (idx << 11));
                                nvert_r = 0;
                                buf->pkt_start = next;
                                /* DEBT(ORDER): Store the next bank start before the next packet cursor. */
                                __asm__ volatile("" : : : "memory");
                                buf->pkt_cur = next;
                            }
                        }
                    }
                }
                {
                    /* DEBT(REG): Keep the following particle index in s4 when advancing the loop. */
                    register u32 next_i __asm__("$20") = ir + 1;
                    /* DEBT(REG): Advance the particle pointer in t0 before the loop test. */
                    register F7Particle *next_p __asm__("$8") = pr + 1;
                    /* DEBT(ORDER): Advance the index and particle pointer together before the loop test. */
                    __asm__ volatile("" : "+r"(next_i), "+r"(next_p));
                    ir = next_i;
                    pr = next_p;
                }
            } while (ir < pool->count);
        }

        {
            /* DEBT(REG): Reserve v0 at the final bank join to reproduce the retail schedule. */
            register u32 dummy_v0 __asm__("$2");
            /* DEBT(FAKE): Model a live v0 at entry to the partial-bank path without emitting an instruction. */
            __asm__("" : "=r"(dummy_v0));
            if (nvert_r != 0) {
                /* DEBT(REG): Use a3 for the final DMA header address. */
                register u8 *start __asm__("$7");
                /* DEBT(REG): Load the packet end in v0 before computing the final byte size. */
                register u8 *cur __asm__("$2");
                /* DEBT(REG): Compute the final signed packet byte length in a2. */
                register s32 diff __asm__("$6");
                /* DEBT(REG): Keep the previous total in t1 through the final DMA kick. */
                register u32 tot __asm__("$9");

                start = (u8 *)buf->last_giftag;
                *(u32 *)start |= 0x8000;
                start = (u8 *)buf->pkt_start;
                cur = (u8 *)buf->pkt_cur;
                diff = cur - start;
                /* DEBT(ORDER): Calculate the final byte length before clearing the DMA header. */
                __asm__ volatile("" : "+r"(diff));
                start -= 0x10;
                MMI_SQ_ZERO(0, start);
                {
                    s32 neg1_f = -1;
                    /* DEBT(REG): Prepare the partial-bank quadword count in v0. */
                    register s32 qwc __asm__("$2");
                    u32 tag_hi_f;
                    /* DEBT(REG): Write the assembled partial-bank DMA tag from a2. */
                    register u32 tagw __asm__("$6");
                    qwc = diff + 15;
                    /* DEBT(ORDER): Form the rounded quadword count before selecting the signed-length path. */
                    __asm__ volatile("" : "+r"(qwc));
                    tag_hi_f = 0x70000000;
                    if (diff > neg1_f) {
                        qwc = diff;
                    }
                    tagw = (qwc >> 4) + tag_hi_f;
                    *(u32 *)start = tagw;
                }
                tot = buf->total_verts;
                d2_wait();
                d2_kick(start);
                /* DEBT(ORDER): Keep the previous total live until the last DMA submission completes. */
                __asm__ volatile("" : "+r"(tot));
                {
                    /* DEBT(REG): Accumulate the final vertex total in a2. */
                    register u32 new_tot __asm__("$6") = tot + nvert_r;
                    buf->total_verts = new_tot;
                }
                /* DEBT(FAKE): Model the v0 value at the DMA-path join without emitting an instruction. */
                __asm__("" : "=r"(dummy_v0));
            }
            {
                u32 *st = D_006F2E60;
                /* DEBT(FAKE): Keep the statistics address dependent on v0 at the partial-bank join. */
                __asm__("" : "+r"(st) : "r"(dummy_v0));
                st[1] += buf->total_verts;
                st[4] += buf->total_verts;
            }
        }
    }
    d2_wait();
    func_002B21E8();
    func_002B39C0(0x1300);
}
