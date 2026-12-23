#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09146 effect initializer (724 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_06a8[];
extern u8 g_ovl_dat_06d0[];
extern int g_ovl_tab_06f8[];
extern int g_ovl_tab_0708[];
extern P8Fade g_ovl_fade[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_4c10;
extern void *g_ovl_ptr_4c14;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_targets_get_center_pos(float *);
extern int effect_target_get_model_id(int);
extern float effect_target_get_ground_y(int);
extern void effect_target_get_pos(int, float *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int demi_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8Fade *fade;
    u8 *q;
    u8 *dat;
    int *tp;
    int id;
    int found;
    float pos[4];
    float y;

    g_ovl_ptr_4c14 = p + 0x40000;
    g_ovl_ptr_4c10 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4c10, 0x40000);
    effect_targets_get_center_pos(pos);
    id = effect_target_get_model_id(0);
    found = 0;
    for (tp = g_ovl_tab_06f8; *tp != -1; tp++) {
        if (*tp == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        y = effect_target_get_ground_y(0) - 40.0f;
    } else {
        effect_target_get_pos(0, pos, 5);
        y = pos[1];
    }
    id = effect_target_get_model_id(-1);
    tp = g_ovl_tab_0708;
    found = 0;
    for (; *tp != -1; tp++) {
        if (*tp == id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        dat = g_ovl_dat_06a8;
    } else {
        dat = g_ovl_dat_06d0;
    }
    ctx = g_ovl_ctx;
    particle_mgr_start(mgr, ctx, 0, 0, 0.27f, 30, effect_apply_damage_all);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = y;
    ctx->trans.v.z = pos[2];
    q = p + 0x140000;
    effect_sound_seq_init(q, g_ovl_res, dat);
    ctx->attachment = q;
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0, 0.27f, 0, 0);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = y;
    ctx->trans.v.z = pos[2];
    fade = g_ovl_fade;
    effect_screen_fade_gray_start(&fade[0], 8, 0, 1.0f, 1.5f);
    effect_screen_fade_gray_start(&fade[1], 16, 80, 1.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
