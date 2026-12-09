/* 09286 trail draw (1036 B). */

#include "common.h"
#include "vu0.h"

#include "../../animated_trail.h"

typedef struct {
    u8 pad00[4];
    u8 rgba[4];
    u8 pad08[8];
    void *mat;
    void *w14;
    u8 pad18[4];
    void *w1C;
} OvlDraw;

extern OvlDraw g_ovl_draw;

extern void fn_ovl_2960(void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD998(void *, void *, float);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD128(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void *func_002CD590(void *, void *);

void ovl_09286_51d8(AnimatedTrail *tr, P9Vec *basis, P9Vec *curPos)
{
    P9Vec mat0[4];
    P9Vec mat1[4];
    P9Vec mat2[4];
    P9Vec p0;
    P9Vec diff;
    P9Vec interp;
    OvlDraw *draw;
    int remain;
    P9Vec *m1 = mat1;
    P9Vec *m2 = mat2;
    int i;
    int idx;
    float acc;
    float segLen;
    P9MotKey *fr;

    fn_ovl_2960(m1, m2);
    fr = &tr->animation.data->key[tr->animation.frame];
    if (tr->animation.active != 0) {
        tr->animation.timer -= 512;
        if (tr->animation.timer <= 0) {
            tr->animation.frame++;
            if (tr->animation.frame >= tr->animation.data->count) {
                if (fr->flags & 0x80) {
                    tr->animation.frame = 0;
                } else {
                    tr->animation.frame--;
                    tr->animation.active = 0;
                    goto done_anim;
                }
            }
            fr = &tr->animation.data->key[tr->animation.frame];
            tr->animation.timer = fr->dur;
        }
    }
done_anim:
    {
        int h = tr->head + 1;
        draw = &g_ovl_draw;
        draw->mat = mat0;
        draw->w1C = 0;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }
    {
        P9Vec *dst = (P9Vec *)((u32)(tr->head << 4) + (u32)tr + 16);
        MMI_COPY_LQ_A3(dst, curPos);
        MMI_COPY_SQ_A3(dst);
    }

    remain = 32;
    acc = 0.0f;
    segLen = 0.0f;
    idx = tr->head;
    for (i = 0; i < tr->steps; i++) {
        if (acc >= segLen) {
            int prev = idx - 1;
            /* DEBT(REG): The VU length calculation returns its float bits through a3 before mtc1. */
            register u32 lenBits __asm__("$7");
            if (prev < 0) {
                prev = 31;
            }
            acc -= segLen;
            MMI_COPY_LQ_A3(&p0, (P9Vec *)((u32)(idx << 4) + (u32)tr + 16));
            MMI_COPY_SQ_A3(&p0);
            func_002DD038(&diff, &tr->position[prev], &p0);
            VU0_LQC2(1, 0, &diff);
            VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
            VU0_OP("vaddy.x $vf1, $vf1, $vf1");
            VU0_OP("vaddz.x $vf1, $vf1, $vf1");
            VU0_OP("vsqrt Q, $vf1x");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf1, $vf0, Q");
            VU0_QMFC2(lenBits, 1);
            __asm__ volatile("mtc1 %1, %0" : "=f"(segLen) : "r"(lenBits));
            idx--;
            if (idx < 0) {
                idx = 31;
            }
            if (--remain <= 0) {
                break;
            }
            if (segLen == 0.0f) {
                continue;
            }
        }

        draw->rgba[0] = (tr->endColor[0] * i + tr->startColor[0] * (tr->steps - i)) / tr->steps;
        draw->rgba[1] = (tr->endColor[1] * i + tr->startColor[1] * (tr->steps - i)) / tr->steps;
        draw->rgba[2] = (tr->endColor[2] * i + tr->startColor[2] * (tr->steps - i)) / tr->steps;
        draw->rgba[3] = (tr->endColor[3] * i + tr->startColor[3] * (tr->steps - i)) / tr->steps;

        if (acc >= segLen) {
            MMI_COPY_LQ_A3(&interp, &p0);
            MMI_COPY_SQ_A3(&interp);
        } else {
            func_002DD998(&interp, &diff, acc / segLen);
            func_002DD020(&interp, &p0, &interp);
            acc += tr->spacing;
        }

        {
            float t = (float)(i + 1) / (float)tr->steps;
            float scale = tr->startScale * (1.0f - t) + tr->endScale * t;
            interp.w = 1.0f;
            func_002DD128(mat0);
            func_002DD998(&mat0[0], &basis[0], scale);
            func_002DD998(&mat0[1], &basis[1], scale);
            func_002DD998(&mat0[2], &basis[2], scale);
            func_002DCE08(&mat0[3], m2, &interp);
            func_002DCE38(mat0, m1, mat0);
        }

        if (draw->rgba[3] != 0) {
            draw->w14 = func_002CD590((u8 *)tr->animation.data + fr->ofs, draw);
        }
    }
}
