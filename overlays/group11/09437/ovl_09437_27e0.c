#include "common.h"

#include "vector_ops.h"
#include "scene.h"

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

void blitz_ace_ball_toss_update(void)
{
    BlitzAceWork *w = g_scene_work;
    float t;

    if (w->ballFrames > 0) {
        w->ballFrames -= 1;
        t = (float)w->ballFrames / 45.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->ballPosition, w->pathStart.f, w->pathEnd.f, t);
    wrap_angle(&w->ballRotation.f[0], 0.9424779f);
    effect_target_make_scale_rot_mtx(1, &w->ballMatrix, &w->ballRotation);
}
