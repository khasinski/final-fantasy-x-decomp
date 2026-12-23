#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09358 effect initializer (612 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_0658[];
extern const P8MotCmd g_ovl_dat_06d0[];
extern P8Motion g_ovl_dat_45f8;
extern void *g_ovl_ptr_5110;
extern void *g_ovl_ptr_5114;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8PObj g_ovl_ctx_b[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void convergence_attach_bone11_cb(P8PObj *);

int convergence_scene_init(void)
{
    P8PppMgr *mgr;
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PObj *ctx;
    float ang;
    float ang2;
    int i;

    g_ovl_ptr_5110 = p;
    g_ovl_ptr_5114 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5110, 0x40000);
    ang = effect_target_get_yaw(-1);
    ctx = &g_ovl_ctx_b[1];
    particle_mgr_start(mgr, ctx, 1, 0, 0.17f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 1);
    ctx->rot.v.y = ang;
    ctx->offset.v.z = -70.0f;
    ctx->trans.v.y += 7.0f;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_0658);
    ctx->attachment = p;
    ctx--;
    particle_mgr_start(mgr, ctx, 0, 66, 0.15f, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 3);
    ang2 = ang + 3.1415927f;
    if (ang2 > 3.1415927f) {
        ang2 -= 6.2831855f;
    } else if (ang2 < -3.1415927f) {
        ang2 += 6.2831855f;
    }
    ctx->rot.v.y = ang2;
    ctx->trans.v.y -= 13.0f;
    ctx = g_ovl_ctx;
    for (i = 0; i < 6; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 2, 0, 0.1f, 0, 0);
        ctx->param.chr = i;
        ctx->rot.v.y = ang;
        ctx->on_tick = convergence_attach_bone11_cb;
    }
    effect_motion_seq_init(-1, &g_ovl_dat_45f8, g_ovl_dat_06d0);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
