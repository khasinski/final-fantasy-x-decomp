#include "p8_motion.h"
#include "p8_particle_setup.h"
/* 09226 effect initializer (424 B). */

typedef struct { u8 pad00[0x68]; float f68; } Ovl09226Obj;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_0540[];
extern const P8MotCmd g_ovl_dat_0568[];
extern P8Motion g_ovl_dat_4c58;
extern void *g_ovl_ptr_4df0;
extern void *g_ovl_ptr_4df4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];

extern void particle_mgr_init(void *, void *, void *, int);
extern Ovl09226Obj *particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_targets_get_center_pos(void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int sonic_boom_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    Ovl09226Obj *obj;
    float rot[4];
    float pos[4];

    g_ovl_ptr_4df0 = p;
    g_ovl_ptr_4df4 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4df0, 0x40000);
    ctx = g_ovl_ctx;
    obj = particle_mgr_start(mgr, ctx, 0, 20, 0.12f, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 1);
    effect_targets_get_center_pos(&ctx->trans.v.x);
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_0540);
    ctx->attachment = p;
    effect_target_get_pos(-1, pos, 3);
    vec3_dir_to_pitch_yaw(rot, pos, &ctx->trans.v.x);
    ctx->rot.v.y = rot[1];
    ctx->offset.v.z = 45.0f;
    ctx->trans.v.y = pos[1] - 6.0f;
    obj->f68 *= 0.7f;
    effect_motion_seq_init(-1, &g_ovl_dat_4c58, g_ovl_dat_0568);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
