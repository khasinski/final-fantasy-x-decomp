#include "p3_overlay.h"
#include "vu0.h"

typedef unsigned long u_long64;

typedef struct S7110Mesh {
    u32 u00;
    u32 u04;
    u32 u08;
    u8 pad0C[6];
    u16 vtx_cnt;
} S7110Mesh;

typedef struct S7110Sub {
    S7110Mesh *mesh;
    void *p04;
} S7110Sub;

typedef struct S7110A0 {
    u32 u00;
    u16 count;
    u8 pad06[10];
    S7110Sub sub;
} S7110A0;

typedef struct S7110Tri {
    u16 i0;
    u16 i1;
    u16 i2;
    u8 pad06[22];
} S7110Tri; /* size 28 */

void func_002B56D8(void *mat, void *a1, void *a2);
float func_002B3DB0(float f);
void func_01B06CA8(void *a0, float *a1, float *a2);

void func_01B07110(S7110A0 *a0, P3FadePool *a1, void *a2, void *a3, float (*vbuf)[4], float f12)
{
    u_long128 mat[4];
    float vec1[4];
    float vec2[4];
    S7110Sub *sub = &a0->sub;
    s32 tri_idx = 0;
    s32 i = 0;

    if ((s32)a0->count > 0) {
        i = 0;
        do {
        S7110Mesh *mesh = sub->mesh;
        u8 *vsrc = (u8 *)mesh + mesh->u08;
        u8 *sec;

        func_002B56D8(mat, a3, sub->p04);
        {
            /* DEBT(REG): Retail loads the scratchpad address into a1 before transforming vertices. */
            register u32 dead_a1 __asm__("$5") = 0x70003F00;
            /* DEBT(REG): The projection setup takes the output buffer in a2 before advancing a separate destination pointer. */
            register float (*vb_tmp)[4] __asm__("$6") = vbuf;
            /* DEBT(REG): The transform setup materializes an unused 32-bit mask in t1. */
            register u_long64 dead_t1 __asm__("$9");
            /* DEBT(REG): The VU transform loop decrements the vertex count in t2. */
            register u32 vcnt __asm__("$10");
            /* DEBT(REG): The VU loop advances its input vector address in t0. */
            register u8 *src_p __asm__("$8");
            /* DEBT(REG): The VU loop advances its output vector address in a3. */
            register float (*dst_p)[4] __asm__("$7");

            /* DEBT(FAKE): Retain the unused scratchpad address alongside the destination buffer in the projection setup. */
            __asm__ volatile("" : "+r"(dead_a1), "+r"(vb_tmp));
            VU0_OP("vmove.xyzw $vf28, $vf0");
            dead_t1 = 0xFFFFFFFFULL;
            /* DEBT(FAKE): Retain the unused mask load emitted by the original transform setup. */
            __asm__ volatile("" : "+r"(dead_t1));
            VU0_LQC2(24, 0, mat);
            VU0_LQC2(25, 0x10, mat);
            VU0_LQC2(26, 0x20, mat);
            VU0_LQC2(27, 0x30, mat);
            vcnt = mesh->vtx_cnt;
            src_p = vsrc;
            dst_p = vb_tmp;
            do {
                VU0_LQC2(28, 0, src_p);
                VU0_OP("vmulax.xyzw ACC, $vf24, $vf28x");
                VU0_OP("vmadday.xyzw ACC, $vf25, $vf28y");
                VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf28z");
                VU0_OP("vmaddw.xyzw $vf31, $vf27, $vf0w");
                vcnt--;
                src_p += 16;
                VU0_SQC2(31, 0, dst_p);
                dst_p++;
            } while ((s32)vcnt > 0);
        }

        {
            /* DEBT(REG): The packet offset occupies a2 when computing the group pointer. */
            register u32 off4 __asm__("$6") = mesh->u04;
            /* DEBT(REG): The first packet type is compared with the literal 16 in t0. */
            register s32 c16 __asm__("$8") = 16;
            sec = (u8 *)mesh + off4;
            /* DEBT(ORDER): Keep the outer index live before testing the first packet type. */
            __asm__ volatile("" : "+r"(i));
            if (*(s8 *)(sec + 1) != c16) {
                goto next_i;
            }
        }
        do {
            S7110Tri *tri = (S7110Tri *)(sec + 32);
            s32 j;

            for (j = 0; j < *(s16 *)(sec + 2); tri++, tri_idx++, j++) {
                /* DEBT(REG): The face lookup and eviction paths share the map pointer in t2. */
                register s16 *tbl __asm__("$10") = a1->map;
                if (tbl[tri_idx] == -1) {
                    u32 i0 = tri->i0;
                    u32 i1 = tri->i1;
                    /* DEBT(REG): The indexed vertex loads form their addresses from the transformed buffer in t0. */
                    register float (*vb)[4] __asm__("$8");
                    /* DEBT(REG): The third vertex index is scaled in a0 while loading the first two heights. */
                    register u32 i2 __asm__("$4");
                    /* DEBT(REG): The center and relative-coordinate calculations both read the first vertex through t3. */
                    register float *v0 __asm__("$11");
                    float *v1;
                    float *v2;
                    /* DEBT(REG): The Y sum accumulates in f3 before the threshold comparison. */
                    register float y0 __asm__("$f3");
                    float y1;
                    float y2;
                    /* DEBT(REG): The mean-height division takes its divisor from f2. */
                    register float c3 __asm__("$f2");

                    /* DEBT(ORDER): Fetch the first two vertex indices before forming their byte offsets. */
                    __asm__ volatile("" : "+r"(i0), "+r"(i1));
                    vb = vbuf;
                    i0 <<= 4;
                    i1 <<= 4;
                    i2 = tri->i2;
                    v0 = (float *)((u8 *)vb + i0);
                    v1 = (float *)((u8 *)vb + i1);
                    y0 = v0[1];
                    i2 <<= 4;
                    y1 = v1[1];
                    /* DEBT(ORDER): Read the second vertex height before computing the third vertex address. */
                    __asm__ volatile("" : "+f"(y1));
                    v2 = (float *)((u8 *)vb + i2);
                    y2 = v2[1];
                    /* DEBT(ORDER): Read the third vertex height before summing the first two. */
                    __asm__ volatile("" : "+f"(y2));
                    y0 += y1;
                    c3 = 3.0f;
                    y0 += y2;
                    y0 = y0 / c3;
                    if (y0 <= f12) {
                        P3FadeEnt *ent;
                        /* DEBT(REG): The VU center calculation transfers the float bits for one third from v0. */
                        register u32 third __asm__("$2");
                        /* DEBT(REG): The optional particle-emission test uses v1 after updating the slot. */
                        register void *a2_chk __asm__("$3");

                        tbl[tri_idx] = a1->nextSlot;
                        ent = &a1->ent[a1->nextSlot];
                        if (ent->faceIndex >= 0) {
                            s32 off = ent->faceIndex << 1;
                            s16 *ep;
                            s32 ev;
                            /* DEBT(FAKE): Select the original 32-bit address add for the evicted face map entry. */
                            MMI_OP3("addu", ep, tbl, off);
                            ev = *ep;
                            if (ev >= 0) {
                                *ep = -2;
                            }
                        }
                        a1->nextSlot = (a1->nextSlot + 1) % a1->n;
                        /* DEBT(ORDER): Finish updating the fade ring index before writing the new center and vertices. */
                        __asm__ volatile("" : : : "memory");

                        third = 0x3EAAAAAB;
                        VU0_LQC2(1, 0, v0);
                        VU0_LQC2(2, 0, v1);
                        VU0_LQC2(3, 0, v2);
                        VU0_OP("vadd.xyzw $vf31, $vf1, $vf2");
                        VU0_QMTC2(4, third);
                        VU0_OP("vadd.xyzw $vf31, $vf31, $vf3");
                        VU0_OP("vmulx.xyz $vf31, $vf31, $vf4x");
                        VU0_OP("vsub.xyz $vf1, $vf1, $vf31");
                        VU0_OP("vsub.xyz $vf2, $vf2, $vf31");
                        VU0_OP("vsub.xyz $vf3, $vf3, $vf31");
                        VU0_SQC2(31, 0, ent);
                        VU0_SQC2(1, 0x20, ent);
                        VU0_SQC2(2, 0x30, ent);
                        VU0_SQC2(3, 0x40, ent);
                        MMI_SQ_ZERO(0x50, ent);
                        {
                            /* DEBT(REG): The initial fixed-point alpha is stored from v0. */
                            register s32 c4096 __asm__("$2") = 4096;
                            ent->h1C = 0;
                            ent->faceIndex = tri_idx;
                            ent->age = 0;
                            /* DEBT(ORDER): Store the face index and age before initializing the slot alpha. */
                            __asm__ volatile("" : : : "memory");
                            ent->alpha = c4096;
                        }

                        a2_chk = a2;
                        /* DEBT(ORDER): Finish initializing the slot before branching to optional particle emission. */
                        __asm__ volatile("" : "+r"(a2_chk));
                        if (a2_chk != 0) {
                            s32 k;
                            for (k = 0; k < 8; k++) {
                                /* DEBT(REG): The position jitter returned in f0 is copied to f3 and added to all three coordinates. */
                                register float r __asm__("$f3") = func_002B3DB0(4.0f);
                                float r2;
                                vec1[0] = ent->center[0] + r;
                                vec1[1] = ent->center[1] + r;
                                vec1[2] = ent->center[2] + r;
                                r2 = func_002B3DB0(16.0f) + -20.0f;
                                vec2[0] = 0.0f;
                                vec2[2] = 0.0f;
                                vec2[1] = r2;
                                func_01B06CA8(a2, vec1, vec2);
                            }
                        }
                    }
                }
            }
            sec = (u8 *)tri;
            {
                s32 b1 = *(s8 *)(sec + 1);
                /* DEBT(REG): The next packet header is compared with 16 in a2. */
                register s32 c16_end __asm__("$6");
                c16_end = 16;
                if (b1 != c16_end) {
                    break;
                }
            }
        } while (1);
    next_i:
        i++;
        {
            /* DEBT(REG): The outer loop reloads the model count through t0 at its back edge. */
            register S7110A0 *a0_t0 __asm__("$8") = a0;
            /* DEBT(ORDER): Keep the model pointer and updated loop index available together at the count test. */
            __asm__("" : "+r"(i) : "r"(a0_t0));
            if (i >= (s32)a0_t0->count) {
                break;
            }
        }
        } while (1);
    }
}
