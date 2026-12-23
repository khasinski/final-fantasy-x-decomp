#include "p8_particle_setup.h"
/* Overlay 09275 effect initializer (404 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_0428[];
extern void *g_ovl_ptr_43c0;
extern void *g_ovl_ptr_43c4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx;

extern void particle_mgr_init(void *, void *, void *, int);
extern int effect_target_is_party(int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int soft_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    u8 *p2;

    g_ovl_ptr_43c4 = p + 0x40000;
    g_ovl_ptr_43c0 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_43c0, 0x40000);
    if (effect_target_is_party(0) == 1) {
        ctx = &g_ovl_ctx;
        particle_mgr_start(mgr, ctx, 0, 0, 20, effect_apply_damage_all, 0.06f);
        effect_target_get_pos(0, &ctx->trans.v.x, 1);
        ctx->trans.v.y -= 2.0f;
    } else {
        ctx = &g_ovl_ctx;
        particle_mgr_start(mgr, ctx, 0, 0, 20, effect_apply_damage_all, 0.06f);
        effect_target_get_pos(0, &ctx->trans.v.x, 4);
    }
    ctx->rot.v.x = -0.2617994f;
    ctx->rot.v.y = effect_target_get_yaw(0);
    p2 = p + 0x140000;
    effect_sound_seq_init(p2, g_ovl_res, g_ovl_dat_0428);
    ctx->attachment = p2;
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
