#include "common.h"

#include "vector_ops.h"
#include "scene.h"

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

void blitz_ace_uw_ascend_update(void)
{
    BlitzAceUwWork *w = g_scene_work;
    float t;

    if (w->pathFrames > 0) {
        w->pathFrames--;
        t = (float)w->pathFrames / 30.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->casterPosition, w->pathStart.f, w->pathEnd.f, t);
}

void blitz_ace_uw_reset_pose(void)
{
    BlitzAceUwWork *w = g_scene_work;

    w->casterRotation.f[0] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);
    copy_vec(&w->casterPosition, &w->origin);
}
