#include "shared/particle/particle_flight.h"
#include "shared/battle/resident_api.h"
#include "particle_state.h"
#include "shared/battle/effect_api.h"

#ifndef ARG_A2
#define ARG_A2 0
#endif

extern P8PObj g_hit_particle;


void doze_ball_impact_cb(Flight *s1)
{
    P8PObj *s0 = &g_hit_particle;

    particle_mgr_start(g_particle_mgr, s0, ARG_A2, 0.1f, 0, 0, effect_apply_damage_all);
    sceVu0CopyVector(s0->trans.f, &s1->target);
    shape_projectile_spawn_bounce_debris(s1);
}
