#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09210 effect initializer (332 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_04a0[];
extern const P8MotCmd g_ovl_dat_04b8[];
extern P8Motion g_ovl_dat_42c8;
extern int g_ovl_timer;
extern void *g_ovl_ptr_4460;
extern void *g_ovl_ptr_4464;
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
extern void effect_motion_particles_hide_caster_task(P8Task *);

int hide_caster_short_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;

    g_ovl_ptr_4460 = p;
    g_ovl_ptr_4464 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4460, 0x40000);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 5, 0.1f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->trans.v.y -= 0.5f;
    ctx->rot.v.y = effect_target_get_yaw(-1);
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_04a0);
    ctx->attachment = p;
    g_ovl_timer = 30;
    effect_motion_seq_init(-1, &g_ovl_dat_42c8, g_ovl_dat_04b8);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_hide_caster_task));
    return 0;
}
