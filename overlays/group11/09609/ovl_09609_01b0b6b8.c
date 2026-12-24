#include "animated_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "ovl_resident.h"
extern ShapeDrawParams g_shape_draw_work;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

void animated_trail_draw(AnimatedTrail *tr, EffectVec *basis, EffectVec *curPos)
{
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
    EffectVec segStart;
    EffectVec diff;
    EffectVec interp;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *screenMtx = mat1;
    EffectVec *cameraMtx = mat2;
    int i;
    int idx;
    float acc;
    float segLen;
    ShapeFrame *fr;

    effect_copy_screen_camera_mtx(screenMtx, cameraMtx);
    fr = ShapePlayerTick(&tr->animation);
    {
        int h = tr->head + 1;
        draw = &g_shape_draw_work;
        draw->matrix = mat0;
        draw->secondMatrix = 0;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }
    {
        EffectVec *dst = ShapeTrailSample(tr, tr->head);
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
            MMI_COPY_VEC_A3(&segStart, ShapeTrailSample(tr, idx));
            sceVu0SubVector(&diff, &tr->position[prev], &segStart);
            VU0_LENGTH_XYZ_A3(segLen, &diff);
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

        SHAPE_RGBA(*draw)[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
        SHAPE_RGBA(*draw)[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
        SHAPE_RGBA(*draw)[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
        SHAPE_RGBA(*draw)[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

        if (acc >= segLen) {
            MMI_COPY_VEC_A3(&interp, &segStart);
        } else {
            sceVu0ScaleVectorXYZ(&interp, &diff, acc / segLen);
            sceVu0AddVector(&interp, &segStart, &interp);
            acc += tr->spacing;
        }

        {
            float t = (float)(i + 1) / (float)tr->steps;
            float scale = tr->startScale * (1.0f - t) + tr->endScale * t;
            interp.w = 1.0f;
            sceVu0UnitMatrix(mat0);
            sceVu0ScaleVectorXYZ(&mat0[0], &basis[0], scale);
            sceVu0ScaleVectorXYZ(&mat0[1], &basis[1], scale);
            sceVu0ScaleVectorXYZ(&mat0[2], &basis[2], scale);
            sceVu0ApplyMatrix(&mat0[3], cameraMtx, &interp);
            sceVu0MulMatrix(mat0, screenMtx, mat0);
        }

        if (SHAPE_RGBA(*draw)[3] != 0) {
            draw->packet = op_shape_draw((u8 *)tr->animation.data + fr->offset, draw);
        }
    }
}
