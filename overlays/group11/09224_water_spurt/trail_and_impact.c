#include "shared/particle/projectile/projectile_flight.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"
#include "shared/math/effect_interpolation.h"
extern u8 g_hit_sound_seq[];
extern u8 g_hit_sound_cmds[];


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
    P8PObj *particle = &g_particles[1];

    particle_mgr_start(&g_particle_mgr, particle, 1, 0.03f, 0, 0, effect_apply_damage_all);
    sceVu0CopyVector(particle->trans.f, &flight->target);
    particle->rot.v.y = wrapped_angle(g_particles[0].rot.v.y + 3.1415927f);
    effect_sound_seq_init(g_hit_sound_seq, g_effect_oef2_data, g_hit_sound_cmds);
    particle->attachment = g_hit_sound_seq;
    g_finish_allowed = 1;
}
