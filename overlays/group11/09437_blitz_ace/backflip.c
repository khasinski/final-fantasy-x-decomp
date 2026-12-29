#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/blitz_ace_scene.h"

extern void blitz_ace_track_caster_opt8_once(P8PObj *);

void blitz_ace_backflip_fx_start(void)
{
    BlitzAceWork *w = g_scene_work;
    P8PObj *o = &w->particles[9];

    particle_mgr_start(&g_particle_mgr, o, 9, 0.01f, 0, 0, 0);
    copy_vec(&w->particles[9].trans, &w->approach);
    o->rot.f[1] = w->yaw;
    o->offset.f[2] = -23.0f;
    o = &w->particles[8];
    particle_mgr_start(&g_particle_mgr, o, 8, 0.01f, 0x22, 0, 0);
    o->rot.f[1] = w->yaw;
    o->on_tick = blitz_ace_track_caster_opt8_once;
}
