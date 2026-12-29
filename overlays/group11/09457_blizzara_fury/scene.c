/* Effect 09457 (Blizzara Fury): init and main task of the whole attack. The init darkens the battle map and starts
 * one particle per hit, 20 frames apart; the target of each hit is random, weighted by the hits it takes. Flying
 * targets get another particle than those on the ground, and each particle applies the damage to its own target. The
 * main task ends the effect when the particles, the caster's motion and the brightening of the map are done. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"
#include "shared/sound/hit_sound.h"
#include "shared/battle/resident_api.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_ground_hit_slot_callbacks[];
extern ScriptSlotCallback g_flying_hit_slot_callbacks[];
extern P8SeqCmd g_hit_sound_cmds[];
extern P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_motion_seq;
extern P8Fade g_screen_fades[2];
extern int g_screen_fade_in_frames_left;
extern void *g_env_tri_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_env_tri_draw_shape1(struct ScriptWork *, int);
extern void effect_env_tri_draw_shape8(struct ScriptWork *, int);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_is_flying(int);
extern int effect_targets_pick_weighted_hits(s8 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern int particle_mgr_update(void *, void *);
extern void vu0_env_tri_set_pkt_buf(void *);
extern void vu0_env_tri_set_rot(float, float);
extern void vu0_env_tri_add_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

void blizzara_fury_main_task(P8Task *task);

int blizzara_fury_scene_init(void)
{
    signed char order[16];
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    int i;
    int delay;
    float yaw;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_env_tri_packet_buf = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_pick_weighted_hits(order);
    ctx = g_hit_particles;
    yaw = effect_target_get_yaw(-1);
    g_ground_hit_slot_callbacks[10] = effect_env_tri_draw_shape1;
    g_flying_hit_slot_callbacks[13] = effect_env_tri_draw_shape8;

    delay = 0;
    for (i = 0; i < g_targets.total; i++, ctx++) {
        int id = order[i];
        float scale = 0.2f;
        P8HitSound *hit;

        scale = op_random_p(scale) * scale + scale;
        if (effect_target_is_flying(id) == 0) {
            particle_mgr_start(mgr, ctx, 0, scale, delay, 20, particle_apply_damage);
            effect_target_get_pos(id, &ctx->trans.v.x, 7);
            ctx->slotCallbacks = g_ground_hit_slot_callbacks;
            ctx->trans.v.y -= 0.5f;
        } else {
            particle_mgr_start(mgr, ctx, 1, scale, delay, 20, particle_apply_damage);
            effect_target_get_pos(id, &ctx->trans.v.x, 5);
            ctx->slotCallbacks = g_flying_hit_slot_callbacks;
        }
        ctx->rot.v.y = yaw;
        ctx->param.chr = effect_target_get_chr_id(id);
        delay += 20;
        hit = (P8HitSound *)(p + 0x1c0000) + i;
        effect_sound_seq_init(&hit->sound, g_ovl_res, g_hit_sound_cmds);
        ctx->attachment = &hit->sound;
    }

    {
        int t = delay - 20;
        g_caster_motion_cmds[0].arg = t;
        effect_motion_seq_init(-1, &g_motion_seq, (t > 0) ? &g_caster_motion_cmds[0] : &g_caster_motion_cmds[1]);
    }
    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 16, delay + 20);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(blizzara_fury_main_task));
    return 0;
}

void blizzara_fury_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_motion_seq);

    vu0_env_tri_add_rot(0.0f, 0.3141592741012573f);
    vu0_env_tri_set_pkt_buf(g_env_tri_packet_buf);
    if (particle_mgr_update(&g_ovl_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_screen_fade_in_frames_left <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
