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

typedef struct F4bBuf {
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
    u_long128 tag1;
    u_long128 tag2;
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

extern u_long128 D_006F2CE0[];
extern u_long128 D_006F2D90[];
extern u32 D_003F395C;
extern u32 D_006F2E60[];

void *func_002B3888(s32 size);
u32 func_002DA610(s32 a0, s32 a1);
void func_002DBA28(u32 a0, u32 a1);
void func_002B56D8(void *dst, void *a, void *b);
void func_002B21E8(void);
void func_002B39C0(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) {
        goto wait;
    }
}

static inline void d2_kick(void *tag)
{
    /* DEBT(REG): Pass the DMA tag address to the channel store through a1. */
    register u32 tadr __asm__("$5") = (u32)tag + 0x80000000UL;
    /* DEBT(REG): Keep the channel base in v0 for the QWC, TADR and CHCR stores. */
    register volatile DmaChanRegs *dma __asm__("$2");
    u32 dummy;
    u32 chcr;
    /* DEBT(ORDER): Form the DMA tag address before materializing the channel base. */
    __asm__ volatile("" : "+r"(tadr));
    dma = (volatile DmaChanRegs *)0x10008000;
    /* DEBT(ORDER): Materialize the DMA channel base before the control word. */
    __asm__ volatile("" : "+r"(dma));
    dummy = 4;
    chcr = 0x105;
    /* DEBT(FAKE): Retain the unused literal 4 emitted alongside the DMA control word. */
    __asm__ volatile("" : "+r"(dummy), "+r"(chcr));
    dma->qwc = 0;
    dma->tadr = tadr;
    dma->chcr = chcr;
}

void func_01B08E08(F4bTris *tris, F4bSub *sub_arg, F4bNode *node, void *mtx0_arg, void *mtx1_arg, void *mtx2_arg)
{
    F4bSub *sub = sub_arg;
    /* DEBT(REG): Keep the first transform across the initial GIF submission and matrix callbacks. */
    register void *mtx0 __asm__("$22") = mtx0_arg;
    void *mtx1 = mtx1_arg;
    void *mtx2 = mtx2_arg;
    F4bBuf *buf;
    u_long128 *t_ce0;
    u_long128 *t_d90;
    /* DEBT(REG): Keep the second scratch pointer across the matrix callback for the VU input loads. */
    register F4bBuf *buf2 __asm__("$19");

    buf = (F4bBuf *)func_002B3888(0x1300);
    *(u_long64 *)((u8 *)buf + 0x00) = 0x70000002ULL;
    *(u_long64 *)((u8 *)buf + 0x08) = 0;
    *(u_long64 *)((u8 *)buf + 0x10) = 0x1000000000008001ULL;
    *(u_long64 *)((u8 *)buf + 0x18) = 0xEEEEEEEEULL;
    t_ce0 = D_006F2CE0;
    t_d90 = D_006F2D90;
    /* DEBT(ORDER): Keep a separate scratch pointer live across the matrix call. */
    __asm__("" : "=r"(buf2) : "0"(buf));
    *(u32 *)((u8 *)buf + 0x20) = sub->bC2;
    *(u32 *)((u8 *)buf + 0x24) = sub->bC3;
    *(u_long64 *)((u8 *)buf + 0x28) = 0x42ULL;
    func_002DA610(0, 0);
    {
        u32 a1_hi = 0x80000000;
        u32 a0_arg = D_003F395C;
        func_002DBA28(a0_arg, (u32)buf | a1_hi);
    }
    func_002DA610(0, 0);

    {
        u_long128 q3 = t_ce0[3];
        /* DEBT(REG): Build the GIF header relative to its scratch address in t0. */
        register u8 *p1100 __asm__("$8") = (u8 *)buf + 0x1100;
        u_long64 tag_lo = 0xB02DC00000000001ULL;
        /* DEBT(REG): Hold the DMA end tag bits apart from its quadword count. */
        register u_long64 tag_hi __asm__("$7") = 0x0412412412EEULL;
        /* DEBT(ORDER): Materialize both halves of the GIF header and its address before copying the template. */
        __asm__ volatile("" : "+r"(p1100), "+r"(tag_lo), "+r"(tag_hi));
        *(u_long128 *)(p1100 + 0x10) = q3;
        *(u_long64 *)((u8 *)buf + 0x1100) = tag_lo;
        *(u_long64 *)(p1100 + 0x08) = tag_hi;
        *(u_long128 *)(p1100 + 0x20) = t_d90[3];
    }
    func_002B56D8(buf, mtx2, mtx1);
    {
        void *v90p = &node->v90;
        VU0_LQC2(12, 0x00, mtx0);
        VU0_LQC2(13, 0x10, mtx0);
        VU0_LQC2(14, 0x20, mtx0);
        VU0_LQC2(15, 0x30, mtx0);
        VU0_LQC2(16, 0x00, buf2);
        VU0_LQC2(17, 0x10, buf2);
        VU0_LQC2(18, 0x20, buf2);
        VU0_LQC2(19, 0x30, buf2);
        VU0_LQC2(20, 0x1200, buf2);
        VU0_LQC2(21, 0x00, v90p);
    }

    buf->f1200 = node->f30;
    {
        float diff = *(volatile float *)&node->f30 - node->f34;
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

    MMI_SQ_ZERO(0x1020, buf);
    MMI_SQ_ZERO(0x1030, buf);

    {
        /* DEBT(REG): Keep the triangle index in t6 across bank submissions. */
        register u32 ir __asm__("$14") = 0;
        /* DEBT(REG): The VU input loads use t4 as the current triangle address. */
        register F4bTri *tr __asm__("$12");
        u32 nvert_r;
        F4bTris *tp = tris;
        u32 p10 = (u32)((u8 *)buf + 0x10);
        u32 cnt0;

        *(volatile u32 *)&buf->pkt_cur = p10;
        cnt0 = tp->count;
        tr = tp->ents;
        *(volatile u32 *)&buf->pkt_start = p10;
        nvert_r = 0;
        if (cnt0 != 0) {
            do {
                /* DEBT(REG): Retail clears a0 at triangle entry even though its value is unused. */
                register u32 a0_z __asm__("$4") = 0;
                /* DEBT(FAKE): Reproduce the unused zero assigned at each triangle entry. */
                __asm__ volatile("" : "+r"(a0_z));

                VU0_LQC2(24, 0x40, tr);
                VU0_OP("vsub.xyz $vf24xyz, $vf24xyz, $vf21xyz");
                VU0_OP("vmul.xyz $vf24xyz, $vf24xyz, $vf24xyz");
                VU0_OP("vaddy.z $vf24z, $vf24z, $vf24y");
                VU0_OP("vsqrt Q, $vf24z");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf24x, $vf0x, Q");
                VU0_SQC2(24, 0x1280, buf);

                VU0_LQC2(25, 0x50, tr);
                VU0_OP("vsub.xyz $vf25xyz, $vf25xyz, $vf21xyz");
                VU0_OP("vmul.xyz $vf25xyz, $vf25xyz, $vf25xyz");
                VU0_OP("vaddy.z $vf25z, $vf25z, $vf25y");
                VU0_OP("vsqrt Q, $vf25z");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf25x, $vf0x, Q");
                VU0_SQC2(25, 0x1290, buf);

                VU0_LQC2(26, 0x60, tr);
                VU0_OP("vsub.xyz $vf26xyz, $vf26xyz, $vf21xyz");
                VU0_OP("vmul.xyz $vf26xyz, $vf26xyz, $vf26xyz");
                VU0_OP("vaddy.z $vf26z, $vf26z, $vf26y");
                VU0_OP("vsqrt Q, $vf26z");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf26x, $vf0x, Q");
                VU0_SQC2(26, 0x12A0, buf);

                {
                    /* DEBT(REG): The three distance comparisons read the outer radius from f0. */
                    register float r0 __asm__("$f0") = buf->f1200;
                    float r1 = buf->f1204;
                    float sc = buf->f1208;
                    float d;

                    tr->b09 = 0;

                    d = buf->d0[0];
                    if (d >= r0) {
                        d = 0.0f;
                    } else if (d <= r1) {
                        d = 128.0f;
                    } else {
                        d = r0 - d;
                        {
                            u32 one = 1;
                            tr->b09 = one;
                        }
                        d *= sc;
                    }
                    tr->a0 = (s8)(s32)d;

                    d = buf->d1[0];
                    if (d >= r0) {
                        d = 0.0f;
                    } else if (d <= r1) {
                        d = 128.0f;
                    } else {
                        d = r0 - d;
                        {
                            u32 one = 1;
                            tr->b09 = one;
                        }
                        d *= sc;
                    }
                    tr->a1 = (s8)(s32)d;

                    d = buf->d2[0];
                    if (d >= r0) {
                        d = 0.0f;
                    } else if (d <= r1) {
                        d = 128.0f;
                    } else {
                        d = r0 - d;
                        {
                            u32 one = 1;
                            tr->b09 = one;
                        }
                        d *= sc;
                    }
                    {
                        /* DEBT(REG): Convert the third vertex alpha in t3 before its byte store. */
                        register s32 a2v __asm__("$11") = (s32)d;
                        tr->a2 = (s8)a2v;
                    }
                }

                {
                    /* DEBT(REG): The packet stores advance a single output cursor in t1. */
                    register u8 *t1 __asm__("$9") = (u8 *)buf->pkt_cur;
                    /* DEBT(REG): Expand the packed constant color in v0 before the vertex stores. */
                    register u32 v0 __asm__("$2");
                    u_long128 qcol;
                    s32 b0;
                    s32 b1;
                    s32 b2;
                    /* DEBT(REG): Keep the following triangle address in t2 across the bank switch. */
                    register F4bTri *next_tr __asm__("$10");
                    /* DEBT(REG): Use t1 for the advanced triangle index at the loop join. */
                    register u32 next_ir __asm__("$9");
                    /* DEBT(REG): Compare the next index against the triangle count in t3. */
                    register u32 tri_cnt __asm__("$11");

                    buf->last_giftag = (u32)t1;
                    /* DEBT(ORDER): Publish the last GIF tag address before filling that tag. */
                    __asm__ volatile("" : : : "memory");
                    *(u_long128 *)t1 = buf->tag0;
                    /* DEBT(ORDER): Write the tag template before advancing the output cursor. */
                    __asm__ volatile("" : "+r"(t1) : : "memory");
                    t1 += 0x10;

                    VU0_LQC2(24, 0x40, tr);
                    VU0_LQC2(25, 0x50, tr);
                    VU0_LQC2(26, 0x60, tr);

                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf24x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf24y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf24z");
                    VU0_OP("vmaddw.xyzw $vf24, $vf19, $vf0w");
                    VU0_OP("vdiv Q, $vf0w, $vf24w");
                    VU0_OP("vwaitq");
                    VU0_OP("vmulq.xyz $vf24xyz, $vf24xyz, Q");
                    VU0_OP("vmulq.w $vf24w, $vf0w, Q");

                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf25x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf25y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf25z");
                    VU0_OP("vmaddw.xyzw $vf25, $vf19, $vf0w");
                    VU0_OP("vdiv Q, $vf0w, $vf25w");
                    VU0_OP("vwaitq");
                    VU0_OP("vmulq.xyz $vf25xyz, $vf25xyz, Q");
                    VU0_OP("vmulq.w $vf25w, $vf0w, Q");

                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf26x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf26y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf26z");
                    VU0_OP("vmaddw.xyzw $vf26, $vf19, $vf0w");
                    VU0_OP("vdiv Q, $vf0w, $vf26w");
                    VU0_OP("vwaitq");
                    VU0_OP("vmulq.xyz $vf26xyz, $vf26xyz, Q");
                    VU0_OP("vmulq.w $vf26w, $vf0w, Q");

                    VU0_OP("vftoi4.xyz $vf24xyz, $vf24xyz");
                    VU0_OP("vftoi4.xyz $vf25xyz, $vf25xyz");
                    VU0_OP("vftoi4.xyz $vf26xyz, $vf26xyz");
                    VU0_SQC2(24, 0x40, t1);
                    VU0_SQC2(25, 0x70, t1);
                    VU0_SQC2(26, 0xA0, t1);
                    *(u32 *)(t1 + 0x4C) = 0;
                    *(u32 *)(t1 + 0x7C) = 0;
                    *(u32 *)(t1 + 0xAC) = 0;

                    VU0_LQC2(28, 0x10, tr);
                    VU0_LQC2(29, 0x20, tr);
                    VU0_LQC2(30, 0x30, tr);
                    VU0_OP("vmulw.xyz $vf28xyz, $vf28xyz, $vf24w");
                    VU0_OP("vmulw.xyz $vf29xyz, $vf29xyz, $vf25w");
                    VU0_OP("vmulw.xyz $vf30xyz, $vf30xyz, $vf26w");
                    VU0_SQC2(28, 0x20, t1);
                    VU0_SQC2(29, 0x50, t1);
                    VU0_SQC2(30, 0x80, t1);

                    *(u_long64 *)(t1 + 0x00) = tr->tag00;
                    /* DEBT(ORDER): Write the texture data before its register selector. */
                    __asm__ volatile("" : : : "memory");
                    *(u_long64 *)(t1 + 0x08) = 6;
                    /* DEBT(ORDER): Write the register selector before the secondary tag. */
                    __asm__ volatile("" : : : "memory");
                    {
                        /* DEBT(REG): Copy the secondary packet tag through v1. */
                        register u_long128 q2 __asm__("$3") = buf->tag2;
                        *(u_long128 *)(t1 + 0x10) = q2;
                    }
                    /* DEBT(ORDER): Finish the secondary tag before the vertex color stores. */
                    __asm__ volatile("" : : : "memory");

                    v0 = 0x80808080;
                    MMI_OP2Z("pextlb", qcol, v0);
                    MMI_OP2Z("pextlh", qcol, qcol);
                    *(u_long128 *)(t1 + 0x30) = qcol;
                    *(u_long128 *)(t1 + 0x60) = qcol;
                    /* DEBT(ORDER): Write the first two vertex colors before the third. */
                    __asm__ volatile("" : : : "memory");
                    *(u_long128 *)(t1 + 0x90) = qcol;

                    b0 = tr->a0;
                    b1 = tr->a1;
                    b2 = tr->a2;
                    t1[0x3C] = b0;
                    t1[0x6C] = b1;
                    t1[0x9C] = b2;
                    t1 += 0xB0;
                    /* DEBT(ORDER): Compute the advanced packet cursor before storing it in scratch. */
                    __asm__ volatile("" : "+r"(t1));
                    nvert_r++;
                    buf->pkt_cur = (u32)t1;
                    /* DEBT(ORDER): Publish the packet cursor before checking the batch limit. */
                    __asm__ volatile("" : : : "memory");

                    {
                        /* DEBT(REG): Branch on the eight-triangle bank limit using t3. */
                        register s32 lt8 __asm__("$11") = ((s32)nvert_r < 8);
                        if (!lt8) {
                            /* DEBT(REG): Form the DMA chain header address in t0. */
                            register u8 *start __asm__("$8");
                            /* DEBT(REG): Load the packet end in v0 for the byte-count subtraction. */
                            register u8 *cur __asm__("$2");
                            /* DEBT(REG): Compute the signed packet byte count in a2 before converting to quadwords. */
                            register s32 diff __asm__("$6");
                            /* DEBT(REG): Assemble the full-bank quadword count in v1. */
                            register s32 qwc __asm__("$3");
                            /* DEBT(REG): Toggle the packet bank index in a2 after the DMA kick. */
                            register u32 idx __asm__("$6");
                            u32 tot;

                            start = (u8 *)buf->last_giftag;
                            *(u32 *)start |= 0x8000;
                            start = (u8 *)buf->pkt_start;
                            cur = (u8 *)buf->pkt_cur;
                            diff = cur - start;
                            /* DEBT(ORDER): Compute the byte count before clearing the DMA header. */
                            __asm__ volatile("" : "+r"(diff));
                            start -= 0x10;
                            MMI_SQ_ZERO(0, start);
                            {
                                s32 neg1 = -1;
                                /* DEBT(REG): Hold the DMA end tag bits apart from its quadword count. */
                                register u32 tag_hi __asm__("$4");
                                /* DEBT(REG): Store the assembled DMA chain tag from a2. */
                                register u32 tagw __asm__("$6");
                                F4bTris *tp2;
                                qwc = diff + 15;
                                tag_hi = 0x70000000;
                                if (diff > neg1) {
                                    qwc = diff;
                                }
                                next_tr = tr + 1;
                                qwc >>= 4;
                                tp2 = tris;
                                /* DEBT(ORDER): Prepare the following triangle, quadword count and mesh pointer before submitting the tag. */
                                __asm__ volatile("" : "+r"(next_tr), "+r"(qwc), "+r"(tp2));
                                tagw = qwc + tag_hi;
                                next_ir = ir + 1;
                                *(volatile u32 *)start = tagw;
                                tri_cnt = *(volatile u16 *)&tp2->count;
                            }
                            /* DEBT(ORDER): Advance the triangle index and reload the count before polling DMA. */
                            __asm__ volatile("" : "+r"(next_ir), "+r"(tri_cnt));
                            idx = buf->buf_idx;
                            tot = buf->total_verts;
                            d2_wait();
                            d2_kick(start);
                            /* DEBT(ORDER): Preserve the bank index and total across the DMA kick. */
                            __asm__ volatile("" : "+r"(idx), "+r"(tot));
                            idx = (idx + 1) & 1;
                            {
                                u32 new_tot = tot + nvert_r;
                                buf->total_verts = new_tot;
                            }
                            buf->buf_idx = idx;
                            {
                                u32 next = (u32)((u8 *)buf + (idx << 11));
                                nvert_r = 0;
                                buf->pkt_start = next;
                                /* DEBT(ORDER): Publish the new bank start before its current cursor. */
                                __asm__ volatile("" : : : "memory");
                                buf->pkt_cur = next;
                            }
                            goto next_tri;
                        }
                    }
                    {
                        /* DEBT(REG): Reload the mesh count from v1 on the partial-bank path. */
                        register F4bTris *tp_else __asm__("$3") = tris;
                        /* DEBT(ORDER): Reload the mesh pointer on the non-flushing path before advancing the triangle. */
                        __asm__ volatile("" : "+r"(tp_else));
                        next_tr = tr + 1;
                        next_ir = ir + 1;
                        tri_cnt = tp_else->count;
                    }
                    /* DEBT(ORDER): Join both packet paths with the following triangle, index and count available. */
                    __asm__ volatile("" : "+r"(next_tr), "+r"(next_ir), "+r"(tri_cnt));
                next_tri:
                    ir = next_ir;
                    tr = next_tr;
                    {
                        /* DEBT(REG): Test the loop index against the reloaded count in v0. */
                        register s32 cmp __asm__("$2") = ((s32)ir < (s32)tri_cnt);
                        if (cmp) {
                            continue;
                        }
                    }
                    break;
                }
            } while (1);
        }

        if (nvert_r != 0) {
            u8 *start;
            /* DEBT(REG): Load the packet end in v0 for the byte-count subtraction. */
            register u8 *cur __asm__("$2");
            /* DEBT(REG): Compute the signed packet byte count in a2 before converting to quadwords. */
            register s32 diff __asm__("$6");
            /* DEBT(REG): Keep the running triangle total in a3 across the last DMA kick. */
            register u32 tot __asm__("$7");

            start = (u8 *)buf->last_giftag;
            *(u32 *)start |= 0x8000;
            start = (u8 *)buf->pkt_start;
            cur = (u8 *)buf->pkt_cur;
            diff = cur - start;
            start -= 0x10;
            MMI_SQ_ZERO(0, start);
            {
                s32 neg1_f = -1;
                s32 qwc;
                u32 tag_hi_f;
                /* DEBT(REG): Store the assembled DMA chain tag from a2. */
                register u32 tagw __asm__("$6");
                qwc = diff + 15;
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
            /* DEBT(ORDER): Keep the previous triangle total live through the partial-bank submission. */
            __asm__ volatile("" : "+r"(tot));
            {
                /* DEBT(REG): Write the final triangle total from a2. */
                register u32 new_tot __asm__("$6") = tot + nvert_r;
                buf->total_verts = new_tot;
            }
        }
        D_006F2E60[1] += buf->total_verts;
        D_006F2E60[4] += buf->total_verts;
    }

    d2_wait();
    func_002B21E8();
    func_002B39C0(0x1300);
}
