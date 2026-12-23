#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09595 effect initializer (444 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_05b8[];
extern u8 g_ovl_dat_05d0[];
extern const P8MotCmd g_ovl_dat_05e8[];
extern P8Motion g_ovl_dat_4468;
extern void *g_ovl_ptr_4730;
extern void *g_ovl_ptr_4734;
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
extern void effect_script_particles_poll(P8Task *);
extern void boss_attach_bone153_cb(P8PObj *);

int boss_gravija_alt_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    u8 *q;

    g_ovl_ptr_4730 = p;
    g_ovl_ptr_4734 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4730, 0x40000);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 70, 1.5f, 130, effect_apply_damage_all);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->offset.v.x = -400.0f;
    ctx->offset.v.z = 200.0f;
    ctx->trans.v.y += 200.0f;
    q = p + 0x140000;
    effect_sound_seq_init(q, res, g_ovl_dat_05b8);
    ctx->attachment = q;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0, 2.0f, 0, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->on_tick = boss_attach_bone153_cb;
    p += 0x140040;
    effect_sound_seq_init(p, res, g_ovl_dat_05d0);
    ctx->attachment = p;
    effect_motion_seq_init(-1, &g_ovl_dat_4468, g_ovl_dat_05e8);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
