#include "common.h"

#include "shared/math/effect_interpolation.h"
#include "shared/blitz_ace_scene.h"

void blitz_ace_landing_start(void) {
    BlitzAceWork *w = g_scene_work;
    P8PObj *o;

    copy_vec(&w->casterPosition, &w->origin);
    o = &w->particles[9];
    particle_mgr_start(&g_particle_mgr, o, 9, 0.016f, 96, 0, 0);
    copy_vec(&o->trans, &w->origin);
    o->rot.f[1] = w->yaw;
    effect_screen_fade_gray_start(&w->fades[1], 0.5f, 1.0f, 30, 60);
}

void blitz_ace_backflip_return_start(void) {
    BlitzAceWork *w = g_scene_work;

    copy_vec(&w->pathStart, &w->casterPosition);
    w->pathStart.v.y = w->origin.v.y - 100.0f;
    wrap_angle(&w->casterRotation.v.x, 3.1415927f);
    w->flipFrames = 20;
}
