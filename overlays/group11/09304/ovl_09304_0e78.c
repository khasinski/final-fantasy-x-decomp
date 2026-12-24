#include "particle_projectile.h"
/* 09304 hit-impact spawner (280 B, 09304 @ 0x01B00E78). */

#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern P8PObj g_hit_particles[];
extern void effect_apply_damage_all(P8PObj *);
extern P8PppMgr g_particle_mgr;
extern u8 g_hit_sound_seq[];
extern u8 g_hit_sound_cmds[];

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);

void spines_impact_cb(ParticleProjectile *o)
{
    P8PObj *s = &g_hit_particles[o->index];
    P8PObjFn extra = o->index == 0 ? effect_apply_damage_all : 0;
    float ang;

    particle_mgr_start(&g_particle_mgr, s, 0, 0.12f, 0, 0, extra);
    sceVu0CopyVector(s->trans.f, o->target);
    ang = o->object.rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(s->rot.f + 1) = ang;
    if (o->index == 0) {
        effect_sound_seq_init(g_hit_sound_seq, g_effect_oef2_data, g_hit_sound_cmds);
        s->attachment = g_hit_sound_seq;
    }
}
