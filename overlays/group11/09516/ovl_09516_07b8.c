#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09516 effect initializer (428 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_0360[];
extern const P8MotCmd g_ovl_dat_0378[];
extern P8Motion g_ovl_dat_4bc8;
extern void *g_ovl_ptr_4ef0;
extern void *g_ovl_ptr_4ef4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8SoundFollower g_ovl_obj;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);
extern void effect_target_set_motion_level(int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int enter_shell_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8SoundFollower *obj;

    g_ovl_ptr_4ef0 = p;
    g_ovl_ptr_4ef4 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4ef0, 0x40000);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 100, 0.6f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 0.5f;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 75, 0.6f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 0.5f;
    obj = &g_ovl_obj;
    effect_sound_follower_start(obj, g_ovl_res, g_ovl_dat_0360, 1);
    obj->target = -1;
    effect_target_set_motion_level(-1, 0);
    effect_motion_seq_init(-1, &g_ovl_dat_4bc8, g_ovl_dat_0378);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
