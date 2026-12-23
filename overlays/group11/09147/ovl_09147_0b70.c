#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09147 effect initializer (452 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_06a8[];
extern void *g_ovl_ptr_4ac0;
extern void *g_ovl_ptr_4ac4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8Fade g_ovl_fade[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_targets_get_center_pos(float *);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int demi_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    float pos[4];

    g_ovl_ptr_4ac0 = p;
    g_ovl_ptr_4ac4 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4ac0, 0x40000);
    effect_targets_get_center_pos(pos);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 0, 0.27f, 30, effect_apply_damage_all);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = pos[1];
    ctx->trans.v.z = pos[2];
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_06a8);
    ctx->attachment = p;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0, 0.27f, 0, 0);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = pos[1];
    ctx->trans.v.z = pos[2];
    effect_screen_fade_gray_start(&g_ovl_fade[0], 8, 0, 1.0f, 1.5f);
    effect_screen_fade_gray_start(&g_ovl_fade[1], 16, 80, 1.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
