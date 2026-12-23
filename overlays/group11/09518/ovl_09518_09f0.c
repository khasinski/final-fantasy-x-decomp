#include "p8_motion.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09518 effect initializer (704 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_0540[];
extern u8 g_ovl_dat_0558[];
extern const P8MotCmd *g_ovl_tab_0570[];
extern P8Motion g_ovl_dat_4908;
extern ColorTrack g_ovl_obj;
extern P8Fade g_ovl_fade[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_4cf0;
extern void *g_ovl_ptr_4cf4;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern int effect_target_get_motion_level(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_wait_done_task(P8Task *);

int boss_gaze_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;
    float scale;

    g_ovl_ptr_4cf0 = p;
    g_ovl_ptr_4cf4 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4cf0, 0x40000);
    ctx = &g_ovl_ctx[0];
    particle_mgr_start(mgr, ctx, 0, 0.8f, 0, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 20.0f;
    ctx->offset.v.z = -150.0f;
    {
        u8 *q1 = p + 0x140040;
        effect_sound_seq_init(q1, g_ovl_res, g_ovl_dat_0558);
        ctx->attachment = q1;
    }
    if ((unsigned int)(effect_target_get_chr_id(0) - 8) < 10) {
        scale = 0.17999999f;
        g_ovl_obj.start[3] = 128;
        g_ovl_obj.start[2] = 255;
        g_ovl_obj.start[1] = 255;
        g_ovl_obj.start[0] = 255;
        g_ovl_obj.end[0] = 255;
        g_ovl_obj.end[1] = 255;
        g_ovl_obj.end[2] = 255;
        g_ovl_obj.end[3] = 0;
        g_ovl_obj.delay = 60;
        g_ovl_obj.blend = 72;
        g_ovl_obj.fix = 0;
        effect_color_flash_start(&g_ovl_obj, 40);
    } else {
        scale = 0.12f;
    }
    ctx = &g_ovl_ctx[1];
    particle_mgr_start(mgr, ctx, 1, scale, 60, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 1);
    ctx->rot.v.y = effect_target_get_yaw(0);
    {
        u8 *q2 = p + 0x140000;
        effect_sound_seq_init(q2, g_ovl_res, g_ovl_dat_0540);
        ctx->attachment = q2;
    }
    fade = g_ovl_fade;
    effect_screen_fade_gray_start(&fade[0], 30, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&fade[1], 30, 80, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    {
        int idx = effect_target_get_motion_level(-1);
        effect_motion_seq_init(-1, &g_ovl_dat_4908, g_ovl_tab_0570[idx]);
    }
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
