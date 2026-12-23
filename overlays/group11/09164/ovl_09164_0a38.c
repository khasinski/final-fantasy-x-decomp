#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"
/* 09164 effect initializer (540 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 particle_apply_damage[];
extern u8 g_ovl_dat_0590[];
extern OvlHdr g_ovl_dat_05e0;
extern void *g_ovl_ptr_5100;
extern void *g_ovl_ptr_5104;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8Fade g_ovl_fade[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int esuna_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int i;
    int delay;

    g_ovl_ptr_5104 = p + 0x40000;
    g_ovl_ptr_5100 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5100, 0x40000);
    i = 0;
    delay = 0;
    if (g_ovl_dat_05e0.count > 0) {
        do {
            P8PObj *ctx = &g_ovl_ctx[i];
            u8 *q;
            particle_mgr_start(mgr, ctx, 0, delay, 0.2f, 20, particle_apply_damage);
            delay += 15;
            effect_target_get_pos(i, &ctx->trans.v.x, 7);
            ctx->trans.v.y -= 0.5f;
            ctx->param.chr = effect_target_get_chr_id(i);
            q = p + ((i << 6) + 0x140000);
            effect_sound_seq_init(q, g_ovl_res, g_ovl_dat_0590);
            ctx->attachment = q;
            i++;
        } while (i < g_ovl_dat_05e0.count);
    }
    effect_screen_fade_gray_start(&g_ovl_fade[0], 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_ovl_fade[1], 16, (g_ovl_dat_05e0.count - 1) * 15 + 24, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
