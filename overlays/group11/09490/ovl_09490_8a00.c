#include "trail_draw.h"
#include "animated_trail.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_copy_screen_camera_mtx(void *, void *);

void animated_trail_draw_gated(AnimatedTrail *tr, EffectVec *basis, EffectVec *curPos) {
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
    EffectVec p0;
    EffectVec diff;
    EffectVec interp;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *m1 = mat1;
    EffectVec *m2 = mat2;
    int i;
    int idx;
    float acc;
    float segLen;
    ShapeAnimation *res;
    ShapeFrame *fr;
    ShapeFrame *cur;

    effect_copy_screen_camera_mtx(m1, m2);
    res = tr->animation.data;
    fr = &res->frames[tr->animation.frame];
    if (Sg_GetCurExecFrames() == 0 && tr->animation.frame <= 0) {
        cur = &res->frames[0];
    } else if (Sg_GetCurExecFrames() == 0) {
        cur = fr;
    } else if (tr->animation.playing == 0) {
        cur = fr;
    } else {
        tr->animation.timer -= 512;
        if (tr->animation.timer <= 0) {
            tr->animation.frame++;
            if (tr->animation.frame >= res->packetCount) {
                if (fr->flags & 0x80) {
                    tr->animation.frame = 0;
                } else {
                    tr->animation.frame--;
                    tr->animation.playing = 0;
                    cur = fr;
                    goto done_anim; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            fr = &res->frames[tr->animation.frame];
            tr->animation.timer = fr->duration;
        }
        cur = fr;
    }
done_anim:
    draw = &D_01B00F20;
    draw->matrix = mat0;
    draw->secondMatrix = 0;
    if (Sg_GetCurExecFrames() != 0) {
        int h = tr->head + 1;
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
            sceVu0ApplyMatrix(&mat0[3], m2, &interp);
            sceVu0MulMatrix(mat0, m1, mat0);
        }

        if (draw->color.channel[3] != 0) {
            draw->packet = op_shape_draw((u8 *)tr->animation.data + cur->offset, draw);
        }
    }
}
