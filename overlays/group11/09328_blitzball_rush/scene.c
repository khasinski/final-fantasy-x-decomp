#include "shared/math/effect_vector_copy.h"
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_flight.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "resources.h"
#include "shared/battle/effect_api.h"

extern P8Motion g_caster_motion_seq;
extern P8PppMgr g_particle_mgr;
extern void *g_ppp_packet_buf;


void blitzball_rush_main_task(P8Task *s2)
{
    EffectVec v;
    s32 s1 = effect_motion_seq_update(&g_caster_motion_seq);
    s32 s0;
    s32 r;

    effect_target_get_pos(-1, &v, 0);
    effect_vec_copy(g_caster_sound_seq, &v);
    s0 = effect_sound_seq_update(g_caster_sound_seq);
    r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    if (r == 1 && s1 == 1 && s0 == 1) {
        s2->arg.value = 3;
        s2->top->fn = effect_task_terminate_after_delay;
    }
}

void blitzball_rush_ground_hit_cb(Flight *s0)
{
    if (s0->pos.x > -55.0f && s0->pos.x < 55.0f && s0->pos.z > -91.0f && s0->pos.y >= 0.0f) {
        P8PObj *obj;

        s0->flags |= 2;
        if (s0->vel.y != 0.0f) {
            float t = 1.0f - (-(s0->pos.y - s0->vel.y) / s0->vel.y);
            s0->pos.x -= s0->vel.x * t;
            s0->pos.z -= s0->vel.z * t;
        }
        s0->pos.y = 0.0f;
        {
            u_long128 *dst = (u_long128 *)&s0->target;
            u_long128 *src = (u_long128 *)&s0->pos;
            /* DEBT(ORDER): Form both addresses before the allocation call. */
            __asm__ volatile("" : "+r"(dst), "+r"(src));
            copyEffectVector(dst, src);
            obj = particle_obj_pool_alloc();
            if (obj != 0) {
                particle_mgr_start(&g_particle_mgr, obj, 0, 0.12f, 0, 0, 0);
                MMI_COPY_VEC_A3(&obj->trans, dst);
            }
        }
        s0->cbMove = 0;
        shape_projectile_spawn_bounce_debris(s0);
    }
}

void blitzball_rush_target_hit_cb(Flight *s1)
{
    P8PObj *particle = particle_obj_pool_alloc();

    if (particle != 0) {
        particle_mgr_start(&g_particle_mgr, particle, 0, 0.12f, 0, 0, particle_apply_damage);
        sceVu0CopyVector(&particle->trans, &s1->target);
        particle->param.chr = effect_target_get_chr_id(s1->index);
        shape_projectile_spawn_bounce_debris(s1);
    }
}
