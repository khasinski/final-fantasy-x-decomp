#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "p8_hit_effect.h"
#include "ovl_resident.h"
/* 09457 effect init + main update (924 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern ScriptSlotCallback g_ovl_dat_0428[];
extern ScriptSlotCallback g_ovl_dat_0470[];
extern P8SeqCmd g_ovl_dat_04c0[];
extern P8MotCmd g_ovl_dat_04d8[];
extern P8Targets g_ovl_dat_0528;
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_ovl_50a8;
extern P8Fade g_ovl_50d0[2];
extern int g_ovl_513c;
extern void *g_ovl_ptr_5150;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_64a0;
extern void *g_ovl_ptr_64a4;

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
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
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
    float f21;

    g_ovl_ptr_64a0 = p;
    g_ovl_ptr_64a4 = p + 0x40000;
    g_ovl_ptr_5150 = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_64a0, 0x40000);
    effect_targets_pick_weighted_hits(order);
    ctx = g_ovl_ctx;
    f21 = effect_target_get_yaw(-1);
    g_ovl_dat_0428[10] = effect_env_tri_draw_shape1;
    g_ovl_dat_0470[13] = effect_env_tri_draw_shape8;

    delay = 0;
    for (i = 0; i < g_ovl_dat_0528.total; i++, ctx++) {
        int id = order[i];
        float f20 = 0.2f;
        P8HitSound *hit;

        f20 = op_random_p(f20) * f20 + f20;
        if (effect_target_is_flying(id) == 0) {
            particle_mgr_start(mgr, ctx, 0, delay, 20, particle_apply_damage, f20);
            effect_target_get_pos(id, &ctx->trans.v.x, 7);
            ctx->slotCallbacks = g_ovl_dat_0428;
            ctx->trans.v.y -= 0.5f;
        } else {
            particle_mgr_start(mgr, ctx, 1, delay, 20, particle_apply_damage, f20);
            effect_target_get_pos(id, &ctx->trans.v.x, 5);
            ctx->slotCallbacks = g_ovl_dat_0470;
        }
        ctx->rot.v.y = f21;
        ctx->param.chr = effect_target_get_chr_id(id);
        delay += 20;
        hit = (P8HitSound *)(p + 0x1c0000) + i;
        effect_sound_seq_init(&hit->sound, g_ovl_res, g_ovl_dat_04c0);
        ctx->attachment = &hit->sound;
    }

    {
        int t = delay - 20;
        g_ovl_dat_04d8[0].arg = t;
        effect_motion_seq_init(-1, &g_ovl_50a8, (t > 0) ? &g_ovl_dat_04d8[0] : &g_ovl_dat_04d8[1]);
    }
    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_ovl_50d0, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_ovl_50d0[1], 0.5f, 1.0f, 16, delay + 20);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(blizzara_fury_main_task));
    return 0;
}

void blizzara_fury_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_ovl_50a8);

    vu0_env_tri_add_rot(0.0f, 0.3141592741012573f);
    vu0_env_tri_set_pkt_buf(g_ovl_ptr_5150);
    if (particle_mgr_update(&g_ovl_mgr, g_ovl_ptr_64a4) == 1 && r == 1 && g_ovl_513c <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
