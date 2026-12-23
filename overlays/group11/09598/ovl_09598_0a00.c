#include "p8_particle_setup.h"
/* 09598 effect initializer (552 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_0540[];
extern u8 g_ovl_dat_0558[];
extern void *g_ovl_ptr_46c0;
extern void *g_ovl_ptr_46c4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);
extern void boss_attach_bone153_cb(P8PObj *);

int boss_negation_variant_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    float ang;

    g_ovl_ptr_46c4 = p + 0x40000;
    g_ovl_ptr_46c0 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_46c0, 0x40000);
    ang = effect_target_get_yaw(-1) + 1.5707964f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 70, 1.2f, 130, effect_apply_damage_all);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = ang;
    ctx->offset.v.x = -400.0f;
    ctx->trans.v.y += 150.0f;
    ctx->offset.v.z = -200.0f;
    {
        u8 *q1 = p + 0x140000;
        effect_sound_seq_init(q1, g_ovl_res, g_ovl_dat_0540);
        ctx->attachment = q1;
    }
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0, 2.0f, 0, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->on_tick = boss_attach_bone153_cb;
    {
        u8 *q2 = p + 0x140040;
        effect_sound_seq_init(q2, g_ovl_res, g_ovl_dat_0558);
        ctx->attachment = q2;
    }
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
