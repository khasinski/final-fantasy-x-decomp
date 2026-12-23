#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09362 effect initializer (400 B). */

typedef struct { int w0; int w4; } OvlPair;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_0540[];
extern const P8MotCmd g_ovl_dat_0558[];
extern OvlPair g_ovl_dat_05a0;
extern u8 quick_fade_death_dissolve_cb[];
extern int g_ovl_w4da0;
extern P8Motion g_ovl_dat_4da8;
extern P8SoundFollower g_ovl_obj;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_50d0;
extern void *g_ovl_ptr_50d4;

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void death_hide_and_terminate_task(P8Task *);

int quick_fade_death_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8SoundFollower *obj;

    g_ovl_ptr_50d0 = p;
    g_ovl_ptr_50d4 = p + 0x40000;
    g_ovl_dat_05a0.w0 = 20;
    g_ovl_dat_05a0.w4 = 0;
    effect_targets_init_field(g_ovl_w4da0);
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_50d0, 0x40000);
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 152, 1.5f, 0, quick_fade_death_dissolve_cb);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0, 0.3f, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 1);
    ctx->trans.v.y -= 5.0f;
    obj = &g_ovl_obj;
    effect_sound_follower_start(obj, res, g_ovl_dat_0540, 1);
    obj->target = -1;
    effect_motion_seq_init(-1, &g_ovl_dat_4da8, g_ovl_dat_0558);
    effect_task_enqueue(effect_task_alloc(death_hide_and_terminate_task));
    return 0;
}
