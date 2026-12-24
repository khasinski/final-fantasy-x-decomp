#include "particle_flight.h"
#include "ovl_resident.h"
#include "externs.h"

#ifndef ARG_A2
#define ARG_A2 0
#endif

extern P8PObj g_hit_particle;
extern u8 effect_apply_damage_all[];

extern void particle_mgr_start(void *, P8PObj *, s32, float, s32, s32, void *);

void doze_ball_impact_cb(Flight *s1)
{
    P8PObj *s0 = &g_hit_particle;

    particle_mgr_start(g_particle_mgr, s0, ARG_A2, 0.1f, 0, 0, effect_apply_damage_all);
    sceVu0CopyVector(s0->trans.f, &s1->target);
    shape_projectile_spawn_bounce_debris(s1);
}
