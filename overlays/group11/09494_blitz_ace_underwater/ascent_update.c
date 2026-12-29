#include "common.h"

#include "shared/math/effect_interpolation.h"
#include "scene.h"

void blitz_ace_uw_ascend_update(void)
{
    BlitzAceWork *w = g_scene_work;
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
    BlitzAceWork *w = g_scene_work;

    w->casterRotation.f[0] = 0.0f;
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);
    copy_vec(&w->casterPosition, &w->origin);
}
