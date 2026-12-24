#include "flight.h"
#include "ovl_resident.h"
#include "externs.h"
extern void effect_apply_damage_all(P8PObj *);
extern u8 g_hit_sound_seq[];
extern u8 g_hit_sound_cmds[];

extern FlightParticle *simple_particle_pool_alloc(void);

void water_spurt_trail_cb(Flight *flight)
{
    s32 i = 0;

    do {
        FlightParticle *p = simple_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(&g_particle_mgr, 1));
        sceVu0CopyVector(&p->pos.x, &flight->pos);
        p->pos.x += op_random(1.0f);
        p->pos.y += op_random(1.0f);
        p->pos.z += op_random(1.0f);
        p->velocity[0] = (frnd() - 1.5f) * 0.5f;
        p->velocity[1] = (frnd() - 1.5f) * 0.5f;
        p->velocity[2] = (frnd() - 1.5f) * 0.5f;
        p->rotZ = 0;
        {
            float sz = (op_random_p(0.5f) + 1.0f) * 0.05f;
            p->endColor.rgba[3] = 0;
            p->life = 16;
            p->colorDuration = 16;
            p->scale = sz;
        }
        i++;
    } while (i < 4);
}

void water_spurt_impact_cb(Flight *flight)
{
    P8PObj *s1 = &g_particles[1];
    float ang;

    particle_mgr_start(&g_particle_mgr, s1, 1, 0.03f, 0, 0, effect_apply_damage_all);
    sceVu0CopyVector(s1->trans.f, &flight->target);
    ang = g_particles[0].rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s1->rot.v.y = ang;
    effect_sound_seq_init(g_hit_sound_seq, g_effect_oef2_data, g_hit_sound_cmds);
    s1->attachment = g_hit_sound_seq;
    g_finish_allowed = 1;
}
