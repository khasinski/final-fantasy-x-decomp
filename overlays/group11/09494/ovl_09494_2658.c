#include "common.h"

#include "p8_math.h"
#include "scene.h"

void blitz_ace_ball_toss_update(void)
{
    BlitzAceUwWork *w = g_scene_work;
    float t;

    if (w->pathFrames > 0) {
        w->pathFrames--;
        t = (float)w->pathFrames / 45.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->ballPosition, w->pathStart.f, w->pathEnd.f, t);
    wrap_angle(&w->ballRotation.f[0], 0.9424779f);
    effect_target_make_scale_rot_mtx(1, &w->ballMatrix, &w->ballRotation);
}
