#include "common.h"

#include "vector_ops.h"
#include "scene.h"

extern u8 g_return_blend_curve[];
extern u8 g_return_pitch_curve[];

extern float float_table_sample_smooth(void *, s32, s32, float);
extern float angle_table_sample_smooth(void *, s32, s32, float);

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

static inline void lerp_vec(void *dst, float *a, float *b, float t) {
    float v[4];
    float u = 1.0f - t;
    s32 i;
    for (i = 0; i < 3; i++) {
        v[i] = b[i] * u + a[i] * t;
    }
    v[3] = 1.0f;
    copy_vec(dst, v);
}

void blitz_ace_uw_landing_start(void) {
    BlitzAceUwWork *w = g_scene_work;

    copy_vec(&w->casterPosition, &w->origin);
    effect_screen_fade_gray_start(&w->fades[1], 30, 60, 0.5f, 1.0f);
}

void blitz_ace_uw_return_start(void) {
    BlitzAceUwWork *w = g_scene_work;

    copy_vec(&w->pathStart, &w->casterPosition);
    w->pathStart.f[1] = w->origin.f[1] - 80.0f;
    wrap_angle(&w->casterRotation.f[0], 3.1415927f);
    w->returnFrames = 60;
}

void blitz_ace_uw_return_update(void) {
    BlitzAceUwWork *w = g_scene_work;

    if (w->returnFrames > 0) {
        float t;
        float a;
        w->returnFrames--;
        t = (float)w->returnFrames / 60.0f;
        t = float_table_sample_smooth(g_return_blend_curve, 8, 1, t * 8.0f);
        lerp_vec(&w->casterPosition, w->pathStart.f, w->origin.f, t);
        a = (float)w->returnFrames / 60.0f;
        a = angle_table_sample_smooth(g_return_pitch_curve, 12, 1, a * 12.0f);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        w->casterRotation.f[0] = a;
        effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);
        if (w->returnFrames == 0) {
            effect_screen_fade_gray_start(&w->fades[1], 30, 0, 0.5f, 1.0f);
        }
    }
}
