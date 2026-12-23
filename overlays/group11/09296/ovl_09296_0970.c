#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09296 effect initializer (312 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 fade_death_dissolve_cb[];
extern u8 g_ovl_dat_0518[];
extern const P8MotCmd g_ovl_dat_0530[];
extern P8Motion g_ovl_dat_4338;
extern void *g_ovl_ptr_44d0;
extern void *g_ovl_ptr_44d4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void death_hide_and_terminate_task(P8Task *);

int fade_death_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;

    g_ovl_ptr_44d0 = p;
    g_ovl_ptr_44d4 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_44d0, 0x40000);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 30, 0.25f, 0, fade_death_dissolve_cb);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->offset.v.z = -5.0f;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_0518);
    ctx->attachment = p;
    effect_motion_seq_init(-1, &g_ovl_dat_4338, g_ovl_dat_0530);
    effect_task_enqueue(effect_task_alloc(death_hide_and_terminate_task));
    return 0;
}
