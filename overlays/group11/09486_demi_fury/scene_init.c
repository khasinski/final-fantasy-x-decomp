/* Effect 09486 (Demi Fury): init of the scene, which sets up all hits of the command at once, 75 frames apart. Every
 * hit is a pair of particles with sound high above the middle of the targets, or at the first target if its model is
 * in a short list, and applies damage to all targets after 30 frames. From the second hit on the place moves a little
 * at random. The screen is brighter than normal meanwhile. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"

extern u8 g_work_mem[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_hit_particles[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern s32 g_optpos17_target_models[];
extern u8 g_hit_sound_cmds[];
extern P8MotCmd g_caster_motion_cmds[];
extern P8Dmg g_target_damage;
extern u8 effect_apply_damage_all[];
extern P8Motion g_motion_seq;
extern P8Fade g_screen_fades[];
extern void effect_motion_particles_wait_done_task(P8Task *);

extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_targets_get_center_pos(P8Vec *);
extern s32 effect_target_get_model_id(s32);
extern float effect_target_get_ground_y(s32);
extern void effect_target_get_pos(s32, P8Vec *, s32);
extern float effect_target_get_yaw(s32);
extern void *particle_mgr_start(void *, void *, s32, float, s32, s32, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, s32, s32);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 demi_fury_scene_init(void)
{
    P8Vec base_pos;
    P8Vec spawn_pos;
    u8 *p = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8PObj *ctx;
    P8Fade *fade;
    s32 id;
    s32 found;
    s32 *tbl;
    float ang;
    s32 i, n;
    s32 delay;
    s32 d;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_targets_get_center_pos(&base_pos);
    id = effect_target_get_model_id(0);
    tbl = g_optpos17_target_models;
    found = 0;
    for (; *tbl != -1; tbl++) {
        if (*tbl == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        base_pos.v.y = effect_target_get_ground_y(0) - 40.0f;
    } else {
        effect_target_get_pos(0, &base_pos, 5);
    }

    ang = effect_target_get_yaw(-1);
    ctx = g_hit_particles;
    delay = 0;
    MMI_COPY_VEC_A3(&spawn_pos, &base_pos);
    n = g_target_damage.amount;
    for (i = 0; i < n; i++) {
        float s;
        u8 *q;
        s32 off;

        s = (op_random_p(0.2f) + 1.0f) * 0.27f;
        particle_mgr_start(mgr, ctx, 0, s, delay, 30, effect_apply_damage_all);
        MMI_COPY_VEC_A3(&ctx->trans, &spawn_pos);
        ctx->rot.v.y = ang;
        off = (i << 6) + 0x140000;
        q = p + off;
        effect_sound_seq_init(q, g_effect_oef2_data, g_hit_sound_cmds);
        ctx->attachment = q;
        ctx++;

        particle_mgr_start(mgr, ctx, 1, s, delay, 0, 0);
        MMI_COPY_VEC_A3(&ctx->trans, &spawn_pos);
        ctx->rot.v.y = ang;
        delay += 75;
        ctx++;

        spawn_pos.v.x = base_pos.v.x + op_random(10.0f);
        spawn_pos.v.y = base_pos.v.y - op_random_p(10.0f);
        spawn_pos.v.z = base_pos.v.z + op_random(10.0f);
    }

    d = delay - 75;
    g_caster_motion_cmds[0].arg = d;
    effect_motion_seq_init(-1, &g_motion_seq, (d > 0) ? &g_caster_motion_cmds[0] : &g_caster_motion_cmds[1]);

    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 1.0f, 1.5f, 8, 0);
    effect_screen_fade_gray_start(&fade[1], 1.5f, 1.0f, 16, delay + 5);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
