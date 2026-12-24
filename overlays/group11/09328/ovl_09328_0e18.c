#include "effect_vector_copy.h"
#include "p8_motion.h"
#include "particle_flight.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

extern P8Motion g_caster_motion_seq;
extern P8PppMgr g_particle_mgr;
extern void *g_ppp_packet_buf;
extern void effect_task_terminate_after_delay(P8Task *);
extern void particle_apply_damage(P8PObj *);

extern int effect_motion_seq_update(P8Motion *);
extern void effect_vec_copy(void *, void *);
extern s32 effect_sound_seq_update(void *);
extern s32 particle_mgr_update(void *, void *);
extern P8PObj *particle_obj_pool_alloc(void);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void shape_projectile_spawn_bounce_debris(Flight *);
extern s32 effect_target_get_chr_id(s32);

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
                u_long128 *out;

                particle_mgr_start(&g_particle_mgr, obj, 0, 0, 0, 0, 0.12f);
                out = (u_long128 *)&obj->trans;
                /* DEBT(ORDER): Compute the translation address before reloading the impact position. */
                __asm__("" : "+r"(out));
                copyEffectVector(out, dst);
            }
        }
        s0->cbMove = 0;
        shape_projectile_spawn_bounce_debris(s0);
    }
}

void blitzball_rush_target_hit_cb(Flight *s1)
{
    P8PObj *s0 = particle_obj_pool_alloc();

    if (s0 != 0) {
        particle_mgr_start(&g_particle_mgr, s0, 0, 0, 0, particle_apply_damage, 0.12f);
        sceVu0CopyVector(&s0->trans, &s1->target);
        s0->param.chr = effect_target_get_chr_id(s1->index);
        shape_projectile_spawn_bounce_debris(s1);
    }
}
