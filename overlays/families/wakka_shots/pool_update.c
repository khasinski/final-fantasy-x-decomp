#include "trail_draw.h"
#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shape_player.h"
#include "vu0.h"
#include "shared/math/effect_interpolation.h"

#include "shared/battle/resident_api.h"
#include "shot_motion_globals.h"

extern void effect_copy_screen_camera_mtx(void *, void *);

void animated_particle_pool_update_gated(P8Task *task) {
    float scaleMatrix[4][4];
    float screenMatrix[4][4];
    float cameraMatrix[4][4];
    float shapeMatrix[4][4];
    float biasedMatrix[4][4];
    s32 i;
    AnimatedParticleSlot *p;
    ShapeDrawParams *draw;
    s32 active;

    if (Sg_GetPause() != 0) {
        return;
    }

    p = g_animated_particle_pool;
    effect_copy_screen_camera_mtx(screenMatrix, cameraMatrix);
    active = 0;
    draw = &g_shape_draw_work;
    draw->matrix = shapeMatrix;
    sceVu0UnitMatrix(scaleMatrix);

    for (i = 0; i < g_animated_particle_pool_size; i++, p++) {
        float scale;
        ShapeFrame *frame;
        s32 show;

        if (p->active == 0) {
            continue;
        }
        active++;
        if (p->delay > 0) {
            if (Sg_GetCurExecFrames() != 0) {
                p->delay--;
            }
            continue;
        }

        if (Sg_GetCurExecFrames() != 0) {
            if ((p->flags & 2) != 0) {
                sceVu0ScaleVectorXYZ(&p->acceleration, &p->acceleration, p->accelerationScale);
            }
            VU0_ADD_XYZ_INPLACE(&p->velocity, &p->acceleration);

            VU0_ADD_XYZ_INPLACE(&p->pos, &p->velocity);
        }

        scale = p->baseScale;
        if (p->scaleDuration > 0) {
            float d = p->scaleFactor;
            float t = (float)p->scaleFrame / (float)p->scaleDuration;
            scale *= (1.0f - t) + d * t;
            if (Sg_GetCurExecFrames() != 0) {
                p->scaleFrame++;
                if (p->scaleFrame > p->scaleDuration) {
                    p->scaleDuration = 0;
                }
            }
        } else {
            scale *= p->scaleFactor;
        }

        scaleMatrix[2][2] = scale;
        scaleMatrix[1][1] = scale;
        scaleMatrix[0][0] = scale;

        wrap_angle(&p->angle, p->angularVelocity);
        sceVu0RotMatrixZ(shapeMatrix, scaleMatrix, p->angle);
        sceVu0ApplyMatrix(shapeMatrix[3], cameraMatrix, &p->pos);

        draw->secondMatrix = 0;
        if ((p->flags & 1) != 0) {
            sceVu0CopyMatrix(biasedMatrix, shapeMatrix);
            biasedMatrix[3][2] += p->zOffset;
            sceVu0MulMatrix(biasedMatrix, screenMatrix, biasedMatrix);
            draw->secondMatrix = biasedMatrix;
        }
        sceVu0MulMatrix(shapeMatrix, screenMatrix, shapeMatrix);

        if (p->colorDuration > 0) {
            s32 t = p->colorFrame;
            if (t < 0) {
                t = -t;
            }
            SHAPE_RGBA(*draw)[0] = (p->endColor.rgba[0] * t + p->startColor.rgba[0] * (p->colorDuration - t)) / p->colorDuration;
            SHAPE_RGBA(*draw)[1] = (p->endColor.rgba[1] * t + p->startColor.rgba[1] * (p->colorDuration - t)) / p->colorDuration;
            SHAPE_RGBA(*draw)[2] = (p->endColor.rgba[2] * t + p->startColor.rgba[2] * (p->colorDuration - t)) / p->colorDuration;
            SHAPE_RGBA(*draw)[3] = (p->endColor.rgba[3] * t + p->startColor.rgba[3] * (p->colorDuration - t)) / p->colorDuration;
            if (Sg_GetCurExecFrames() != 0) {
                p->colorFrame++;
                if (p->colorFrame > p->colorDuration) {
                    p->colorDuration = 0;
                }
            }
        } else {
            draw->color = p->endColor.packed;
        }

        frame = ShapePlayerTickGated(&p->animation);
        show = 1;
        if (p->life < 0) {
            show = p->animation.playing;
        }
        if (show == 1) {
            draw->packet = op_shape_draw((u8 *)p->animation.data + frame->offset, draw);
        } else {
            p->life = 1;
        }

        if (p->life > 0) {
            if (Sg_GetCurExecFrames() != 0) {
                p->life--;
            }
            if (p->life == 0) {
                p->active = 0;
            }
        }
    }

    g_active_particle_count = active;
}
