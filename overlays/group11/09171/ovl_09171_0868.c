#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"
/* 09171 effect initializer (572 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 particle_apply_damage[];
extern u8 g_ovl_dat_0388[];
extern u8 g_ovl_dat_03a0[];
extern OvlHdr g_ovl_hdr;
extern void *g_ovl_ptr_4f50;
extern void *g_ovl_ptr_4f54;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8Fade g_ovl_fade[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_height_scale(int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int shell_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int n;
    u8 *dat;
    int i;
    int delay = 0;

    g_ovl_ptr_4f54 = p + 0x50000;
    g_ovl_ptr_4f50 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4f50, 0x50000);
    n = g_ovl_hdr.count;
    dat = (n == 1) ? g_ovl_dat_03a0 : g_ovl_dat_0388;
    for (i = 0; i < n; i++) {
        float s = effect_target_get_height_scale(i) * 0.14f;
        P8PObj *ctx = &g_ovl_ctx[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, delay, s, 20, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y += 10.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x150000);
        effect_sound_seq_init(q, g_ovl_res, dat);
        ctx->attachment = q;
    }
    effect_screen_fade_gray_start(&g_ovl_fade[0], 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_ovl_fade[1], 16, (g_ovl_hdr.count - 1) * 15 + 29, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
