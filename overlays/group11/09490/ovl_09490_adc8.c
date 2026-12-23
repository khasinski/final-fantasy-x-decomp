#include "trail_draw.h"
#include "trail_scene.h"
#include "shape_player_gated.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef union {
    u_long128 q;
    float f[4];
} VecQ;

typedef struct {
    VecQ row[4];
} Mat4;


extern void effect_copy_screen_camera_mtx(void *, void *);

static inline void wrap_angle(float *a, float d) {
    float v = *a + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *a = v;
}

void animated_particle_pool_update_gated(P8Task *task) {
    Mat4 m0;
    Mat4 m1;
    Mat4 m2;
    Mat4 m3;
    Mat4 m4;
    s32 i;
    AnimatedParticleSlot *p;
    ShapeDrawParams *draw;
    s32 active;

    if (Sg_GetPause() != 0) {
        return;
    }

    p = g_animated_particle_pool;
    effect_copy_screen_camera_mtx(&m1, &m2);
    active = 0;
    draw = &g_shape_draw_work;
    draw->matrix = &m3;
    sceVu0UnitMatrix(&m0);

    for (i = 0; i < g_animated_particle_pool_size; i++, p++) {
        float sc;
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

        sc = p->baseScale;
        if (p->scaleDuration > 0) {
            float d = p->scaleFactor;
            float t = (float)p->scaleFrame / (float)p->scaleDuration;
            sc *= (1.0f - t) + d * t;
            if (Sg_GetCurExecFrames() != 0) {
                p->scaleFrame++;
                if (p->scaleFrame > p->scaleDuration) {
                    p->scaleDuration = 0;
                }
            }
        } else {
            sc *= p->scaleFactor;
        }

        m0.row[2].f[2] = sc;
        m0.row[1].f[1] = sc;
        m0.row[0].f[0] = sc;

        wrap_angle(&p->angle, p->angularVelocity);
        sceVu0RotMatrixZ(&m3, &m0, p->angle);
        sceVu0ApplyMatrix(&m3.row[3], &m2, &p->pos);

        draw->secondMatrix = 0;
        if ((p->flags & 1) != 0) {
            sceVu0CopyMatrix(&m4, &m3);
            m4.row[3].f[2] += p->zOffset;
            sceVu0MulMatrix(&m4, &m1, &m4);
            draw->secondMatrix = &m4;
        }
        sceVu0MulMatrix(&m3, &m1, &m3);

        if (p->colorDuration > 0) {
            s32 t = p->colorFrame;
            if (t < 0) {
                t = -t;
            }
            draw->color.channel[0] = (p->endColor.rgba[0] * t + p->startColor.rgba[0] * (p->colorDuration - t)) / p->colorDuration;
            draw->color.channel[1] = (p->endColor.rgba[1] * t + p->startColor.rgba[1] * (p->colorDuration - t)) / p->colorDuration;
            draw->color.channel[2] = (p->endColor.rgba[2] * t + p->startColor.rgba[2] * (p->colorDuration - t)) / p->colorDuration;
            draw->color.channel[3] = (p->endColor.rgba[3] * t + p->startColor.rgba[3] * (p->colorDuration - t)) / p->colorDuration;
            if (Sg_GetCurExecFrames() != 0) {
                p->colorFrame++;
                if (p->colorFrame > p->colorDuration) {
                    p->colorDuration = 0;
                }
            }
        } else {
            draw->color.word = p->endColor.packed;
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
