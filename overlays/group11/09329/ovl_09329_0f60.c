#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

#ifndef ARG_A2
#define ARG_A2 0
#endif

typedef struct {
    u8 pad00[0xD0];
    u8 vecD0[0x10];
} Obj130_09329_0f60;

extern Obj130_09329_0f60 g_hit_particle;
extern u8 effect_apply_damage_all[];

extern void particle_mgr_start(void *, void *, s32, s32, s32, void *, float);

void doze_ball_impact_cb(u8 *s1)
{
    Obj130_09329_0f60 *s0 = &g_hit_particle;

    particle_mgr_start(g_particle_mgr, s0, ARG_A2, 0, 0, effect_apply_damage_all, 0.1f);
    sceVu0CopyVector(s0->vecD0, s1 + 0x260);
    shape_projectile_spawn_bounce_debris(s1);
}
