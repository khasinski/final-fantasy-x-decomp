#include "common.h"

#include "shared/blitz_ace_scene.h"

extern void blitz_ace_track_ball_opt6_once(P8PObj *);

void blitz_ace_kick_flash_start(void)
{
    BlitzAceWork *w = g_scene_work;
    P8PObj *s = &w->particles[5];

    particle_mgr_start(&g_particle_mgr, s, 5, 0.00700000022f, 13, 0, 0);
    s->rot.f[0] = 0.785398185f;
    s->on_tick = blitz_ace_track_ball_opt6_once;
    s->rot.f[1] = w->yaw;
}
