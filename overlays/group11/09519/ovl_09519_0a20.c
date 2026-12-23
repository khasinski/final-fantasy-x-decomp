#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09519 effect initializer (396 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_05b8[];
extern const P8MotCmd g_ovl_dat_05d0[];
extern P8Motion g_ovl_dat_5098;
extern void *g_ovl_ptr_5310;
extern void *g_ovl_ptr_5314;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8SoundFollower g_ovl_obj;
extern P8Fade g_ovl_fade[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern float effect_target_get_yaw(int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_wait_done_task(P8Task *);

int sin_gravija_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8SoundFollower *obj;
    P8Fade *fade;

    g_ovl_ptr_5310 = p;
    g_ovl_ptr_5314 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5310, 0x40000);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 60, 0.35f, 130, effect_apply_damage_all);
    ctx->offset.v.z = -70.0f;
    ctx->rot.v.y = effect_target_get_yaw(-1);
    obj = &g_ovl_obj;
    effect_sound_follower_start(obj, g_ovl_res, g_ovl_dat_05b8, 1);
    obj->target = -1;
    fade = g_ovl_fade;
    effect_screen_fade_gray_start(&fade[0], 30, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&fade[1], 30, 220, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_motion_seq_init(-1, &g_ovl_dat_5098, g_ovl_dat_05d0);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
