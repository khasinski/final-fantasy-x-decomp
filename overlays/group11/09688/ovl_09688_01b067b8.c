#include "seeded_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "ovl_resident.h"
extern ShapeDrawParams g_shape_draw_work;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

void seeded_trail_draw_zbias(SeededTrail *tr, EffectVec *basis, EffectVec *curPos) {
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
    EffectVec mat3[4];
    EffectVec segStart;
    EffectVec diff;
    EffectVec interp;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *screenMtx = mat1;
    EffectVec *cameraMtx = mat2;
    int i;
    int idx;
    int seed;
    float segLen;
    float acc;

    effect_copy_screen_camera_mtx(screenMtx, cameraMtx);
    draw = &g_shape_draw_work;
    draw->matrix = mat0;
    draw->secondMatrix = mat3;

    {
        EffectVec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    {
        int h = idx + 1;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }

    remain = 32;
    segLen = 0.0f;
    acc = segLen;
    seed = tr->seed;
    ShapePlayerTick(&tr->animation);
    for (i = 0; i < tr->steps; i++) {
        if (acc >= segLen) {
            int prev = idx - 1;
            if (prev < 0) {
                prev = 31;
            }
            acc -= segLen;
            if (tr->valid[prev] != 1) {
                break;
            }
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

        seed = (seed * 0x80D + 7) & 0xFFFF;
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
            sceVu0RotMatrixZ(mat0, mat0, ((float)(seed - 0x7FFF) * (1.0f / 32768.0f)) * 3.1415927f);
            sceVu0ApplyMatrix(&mat0[3], cameraMtx, &interp);
            sceVu0CopyMatrix(mat3, mat0);
            mat3[3].z += -3.0f;
            sceVu0MulMatrix(mat3, screenMtx, mat3);
            sceVu0MulMatrix(mat0, screenMtx, mat0);
        }

        if (SHAPE_RGBA(*draw)[3] != 0) {
            draw->packet = op_shape_draw(SeededTrailImage(tr, seed), draw);
        }
    }
}
