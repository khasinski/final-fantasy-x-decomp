#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"
/* 09221 effect initializer (652 B). */

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float fD0;
    float fD4;
    u8 padD8[0x10];
    float fE8;
    u8 padEC[0x24];
    void *w110;
    u8 pad114[0x1C];
} Ovl09221Ctx;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_04f0[];
extern const P8MotCmd g_ovl_dat_0518[];
extern OvlHdr g_ovl_hdr;
extern u8 effect_apply_damage_all[];
extern P8Motion g_ovl_dat_4d08;
extern Ovl09221Ctx g_ovl_ctx[];
extern P8PppMgr g_ovl_mgr;
extern Ovl09221Ctx g_ovl_ctx_b;
extern void *g_ovl_ptr_6400;
extern void *g_ovl_ptr_6404;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, void *, float *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int ultrasonics_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr;
    Ovl09221Ctx *ctx;
    float rot[4];
    float pos[4];
    int i;

    g_ovl_ptr_6400 = p;
    g_ovl_ptr_6404 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6400, 0x40000);
    ctx = &g_ovl_ctx_b;
    particle_mgr_start(mgr, ctx, 0, 20, 0.04f, 0, 0);
    effect_target_get_pos(-1, &ctx->fD0, 0);
    ctx->fC4 = effect_target_get_yaw(-1);
    ctx->fD4 += 3.0f;
    ctx->fE8 -= 15.0f;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_ovl_dat_04f0);
    ctx->w110 = p;
    effect_target_get_pos(-1, pos, 1);
    for (i = 0; i < g_ovl_hdr.count; i++) {
        float *pos2;
        ctx = &g_ovl_ctx[i * 2];
        particle_mgr_start(mgr, ctx, 1, 35, 0.15f, 0, effect_apply_damage_all);
        effect_target_get_pos(i, &ctx->fD0, 1);
        ctx->fC4 = effect_target_get_yaw(i);
        ctx++;
        particle_mgr_start(mgr, ctx, 2, 35, 0.36f, 0, 0);
        pos2 = &ctx->fD0;
        effect_target_get_pos(i, pos2, 3);
        vec3_dir_to_pitch_yaw(rot, pos2, pos);
        ctx->fC4 = rot[1];
        ctx->fE8 -= 4.0f;
    }
    effect_motion_seq_init(-1, &g_ovl_dat_4d08, g_ovl_dat_0518);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
