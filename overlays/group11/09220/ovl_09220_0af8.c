#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09220 effect initializer (560 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_0680[];
extern const P8MotCmd g_ovl_dat_06a8[];
extern P8Motion g_ovl_dat_4e38;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_5100;
extern void *g_ovl_ptr_5104;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void gaze_attach_bone52_cb(P8PObj *);

int gaze_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    float *pos0;
    float *pos1;
    float rot[4];
    float ang;

    g_ovl_ptr_5100 = p;
    g_ovl_ptr_5104 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5100, 0x40000);
    ctx = &g_ovl_ctx[0];
    pos0 = &ctx->trans.v.x;
    particle_mgr_start(mgr, ctx, 0, 0, 0.4f, 0, 0);
    effect_target_get_pos(-1, pos0, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->on_tick = gaze_attach_bone52_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_0680);
    ctx->attachment = p;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 23, 0.1f, 0, effect_apply_damage_all);
    pos1 = &ctx->trans.v.x;
    effect_target_get_pos(0, pos1, 1);
    ctx->trans.v.y -= 2.0f;
    ctx->offset.v.z = -2.0f;
    vec3_dir_to_pitch_yaw(rot, pos0, pos1);
    g_ovl_ctx[0].rot.v.x = rot[0];
    ang = rot[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    g_ovl_ctx[1].rot.v.y = ang;
    effect_motion_seq_init(-1, &g_ovl_dat_4e38, g_ovl_dat_06a8);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
