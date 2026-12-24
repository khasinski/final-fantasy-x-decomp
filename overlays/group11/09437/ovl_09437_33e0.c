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

void blitz_ace_landing_start(void) {
    BlitzAceWork *w = g_scene_work;
    P8PObj *o;

    copy_vec(&w->casterPosition, &w->origin);
    o = &w->particles[9];
    particle_mgr_start(&g_particle_mgr, o, 9, 96, 0, 0, 0.016f);
    copy_vec(&o->trans, &w->origin);
    o->rot.f[1] = w->yaw;
    effect_screen_fade_gray_start(&w->fades[1], 30, 60, 0.5f, 1.0f);
}

void blitz_ace_backflip_return_start(void) {
    BlitzAceWork *w = g_scene_work;

    copy_vec(&w->pathStart, &w->casterPosition);
    w->pathStart.v.y = w->origin.v.y - 100.0f;
    wrap_angle(&w->casterRotation.v.x, 3.1415927f);
    w->flipFrames = 20;
}
