#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09425 effect initializer (580 B). */

typedef struct {
    int w0;
    int w4;
    u8 pad08[0x0C];
    u8 b14;
} OvlCfg;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern const P8MotCmd g_ovl_dat_0658[];
extern const P8MotCmd g_ovl_dat_0668[];
extern OvlCfg g_ovl_cfg;
extern u8 dual_fade_death_dissolve_cb[];
extern int g_ovl_w4820;
extern P8Motion g_ovl_snd0;
extern P8Motion g_ovl_snd1;
extern P8Fade g_ovl_fade[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_4b90;
extern void *g_ovl_ptr_4b94;

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern void effect_se_play(void *, int, int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void dual_fade_death_main_task(P8Task *);

int dual_fade_death_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;

    g_ovl_ptr_4b94 = p + 0x40000;
    g_ovl_cfg.w0 = 20;
    g_ovl_cfg.b14 = 21;
    g_ovl_ptr_4b90 = p;
    g_ovl_cfg.w4 = 1;
    effect_targets_init_field(g_ovl_w4820);
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4b90, 0x40000);
    ctx = &g_ovl_ctx[1];
    particle_mgr_start(mgr, ctx, 1, 120, 0.35f, 110, dual_fade_death_dissolve_cb);
    effect_target_get_pos(-1, &ctx->trans.v.x, 3);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 10.0f;
    ctx--;
    particle_mgr_start(mgr, ctx, 0, 0, 0.15f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 1.0f;
    fade = g_ovl_fade;
    effect_screen_fade_gray_start(fade, 90, 0, 1.0f, 0.5f);
    fade->end[0] = 0.75f;
    fade++;
    effect_screen_fade_gray_start(fade, 32, 280, 0.5f, 1.0f);
    fade->start[0] = 0.75f;
    effect_set_map_color_mod(1);
    effect_se_play(res, 0, 64, 256);
    effect_motion_seq_init(-1, &g_ovl_snd0, g_ovl_dat_0658);
    effect_motion_seq_init(0, &g_ovl_snd1, g_ovl_dat_0668);
    effect_task_enqueue(effect_task_alloc(dual_fade_death_main_task));
    return 0;
}
