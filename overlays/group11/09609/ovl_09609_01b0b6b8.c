#include "animated_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "ovl_resident.h"
extern ShapeDrawParams D_01B01240;

extern void func_01B08CC8(void *, void *);
extern void *func_002CD590(void *, ShapeDrawParams *);

void func_01B0B6B8(AnimatedTrail *tr, P9Vec *basis, P9Vec *curPos)
{
    P9Vec mat0[4];
    P9Vec mat1[4];
    P9Vec mat2[4];
    P9Vec p0;
    P9Vec diff;
    P9Vec interp;
    ShapeDrawParams *draw;
    int remain;
    P9Vec *m1 = mat1;
    P9Vec *m2 = mat2;
    int i;
    int idx;
    float acc;
    float segLen;
    ShapeFrame *fr;

    func_01B08CC8(m1, m2);
    fr = ShapePlayerTick(&tr->animation);
    {
        int h = tr->head + 1;
        draw = &D_01B01240;
        draw->matrix = mat0;
        draw->secondMatrix = 0;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }
    {
        P9Vec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
    }

    remain = 32;
    acc = 0.0f;
    segLen = 0.0f;
    idx = tr->head;
    for (i = 0; i < tr->steps; i++) {
        if (acc >= segLen) {
            int prev = idx - 1;
            if (prev < 0) {
                prev = 31;
            }
            acc -= segLen;
            MMI_COPY_VEC_A3(&p0, ShapeTrailSample(tr, idx));
            func_002DD038(&diff, &tr->position[prev], &p0);
            __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                             "vmul.xyz $vf1, $vf1, $vf1\n"
                             "vaddy.x  $vf1, $vf1, $vf1\n"
                             "vaddz.x  $vf1, $vf1, $vf1\n"
                             "vsqrt    Q, $vf1x\n"
                             "vwaitq\n"
                             "vaddq.x  $vf1, $vf0, Q\n"
                             "qmfc2    $7, $vf1\n"
                             "mtc1     $7, %0"
                             : "=f"(segLen)
                             : "r"(&diff)
                             : "$7", "memory");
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

        draw->color.channel[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
        draw->color.channel[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
        draw->color.channel[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
        draw->color.channel[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

        if (acc >= segLen) {
            MMI_COPY_VEC_A3(&interp, &p0);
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

        if (draw->color.channel[3] != 0) {
            draw->packet = func_002CD590((u8 *)tr->animation.data + fr->offset, draw);
        }
    }
}
