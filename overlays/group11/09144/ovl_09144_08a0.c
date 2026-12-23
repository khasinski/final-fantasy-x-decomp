#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09144 effect initializer (584 B). */

typedef struct {
    float r0, g0, b0;
    float r1, g1, b1;
    int t0, d0, t1, d1, id, d2;
    unsigned short flags;
} OvlColorFade_09144_08a0;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_0450[];
extern u8 effect_apply_damage_all[];
extern P8Fade g_ovl_fade[];
extern OvlColorFade_09144_08a0 g_ovl_cfade;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern void *g_ovl_ptr_4a50;
extern void *g_ovl_ptr_4a54;

extern void particle_mgr_init(void *, void *, void *, int);
extern int effect_target_is_flying(int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_target_shade_pulse_start(void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void bio_main_task(P8Task *);

int bio_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    P8Fade *fade;
    P8Task *t;
    u8 *q;

    g_ovl_ptr_4a54 = p + 0x40000;
    g_ovl_ptr_4a50 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4a50, 0x40000);
    if (effect_target_is_flying(0) == 0) {
        ctx = &g_ovl_ctx[0];
        particle_mgr_start(mgr, ctx, 0, 0, 0.12f, 30, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v.x, 7);
        ctx->trans.v.y -= 0.5f;
    } else {
        ctx = &g_ovl_ctx[1];
        particle_mgr_start(mgr, ctx, 1, 0, 0.12f, 30, effect_apply_damage_all);
        effect_target_get_pos(0, &ctx->trans.v.x, 5);
    }
    q = p + 0x140000;
    effect_sound_seq_init(q, g_ovl_res, g_ovl_dat_0450);
    ctx->attachment = q;
    g_ovl_cfade.r0 = 0.5f;
    g_ovl_cfade.g0 = 1.3f;
    g_ovl_cfade.b0 = 0.5f;
    g_ovl_cfade.t0 = 32;
    g_ovl_cfade.d0 = 12;
    g_ovl_cfade.t1 = 16;
    g_ovl_cfade.d1 = 58;
    g_ovl_cfade.id = 0;
    effect_target_shade_pulse_start(&g_ovl_cfade);
    fade = g_ovl_fade;
    effect_screen_fade_gray_start(&fade[0], 8, 0, 1.0f, 0.5f);
    fade[0].end[1] = 0.7f;
    effect_screen_fade_gray_start(&fade[1], 16, 74, 0.5f, 1.0f);
    fade[1].start[1] = 0.7f;
    effect_set_map_color_mod(1);
    t = effect_task_alloc(bio_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
