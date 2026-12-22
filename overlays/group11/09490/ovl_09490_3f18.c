#include "trail_draw.h"
#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

void seeded_trail_draw_zbias_gated(SeededTrail *tr, EffectVec *basis, float *curPos) {
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
    EffectVec mat3[4];
    EffectVec p0;
    EffectVec diff;
    EffectVec interp;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *m1 = mat1;
    EffectVec *m2 = mat2;
    int i;
    int idx;
    int seed;
    ShapeAnimation *data;
    ShapeFrame *frame;
    float segLen;
    float acc;

    effect_copy_screen_camera_mtx(m1, m2);
    draw = &D_01B00F20;
    draw->matrix = mat0;
    draw->secondMatrix = mat3;

    {
        EffectVec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    if (Sg_GetCurExecFrames() != 0) {
        int h = tr->head + 1;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }

    remain = 32;
    segLen = 0.0f;
    seed = tr->seed;
    acc = segLen;
    /* The pause checks can change playback state. Capture the old frame first. */
    data = tr->animation.data;
    frame = ShapePlayerFrame(data, tr->animation.frame);
    if ((Sg_GetCurExecFrames() != 0 || tr->animation.frame > 0) && Sg_GetCurExecFrames() != 0) {
        if (tr->animation.playing && (tr->animation.timer -= 0x200) <= 0) {
            if (++tr->animation.frame >= data->packetCount) {
                if (frame->flags & 0x80) {
                    tr->animation.frame = 0;
                } else {
                    tr->animation.frame--;
                    tr->animation.playing = 0;
                    goto done_anim; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            frame = ShapePlayerFrame(data, tr->animation.frame);
            tr->animation.timer = frame->duration;
        }
    }
done_anim:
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
            MMI_COPY_VEC_A3(&p0, ShapeTrailSample(tr, idx));
            sceVu0SubVector(&diff, &tr->position[prev], &p0);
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
        draw->color.channel[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
        draw->color.channel[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
        draw->color.channel[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
        draw->color.channel[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

        if (acc >= segLen) {
            MMI_COPY_VEC_A3(&interp, &p0);
        } else {
            sceVu0ScaleVectorXYZ(&interp, &diff, acc / segLen);
            sceVu0AddVector(&interp, &p0, &interp);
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
            sceVu0ApplyMatrix(&mat0[3], m2, &interp);
            sceVu0CopyMatrix(mat3, mat0);
            mat3[3].z += -3.0f;
            sceVu0MulMatrix(mat3, m1, mat3);
            sceVu0MulMatrix(mat0, m1, mat0);
        }

        if (draw->color.channel[3] != 0) {
            draw->packet = op_shape_draw(SeededTrailImage(tr, seed), draw);
        }
    }
}
