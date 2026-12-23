#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"
/* 09161 effect initializer (672 B). */

#include "../../types/Ovl09158Obj.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 particle_apply_damage[];
extern u8 g_ovl_dat_0568[];
extern u8 g_ovl_dat_0580[];
extern OvlHdr g_ovl_hdr;
extern void *g_ovl_ptr_5b10;
extern void *g_ovl_ptr_5b14;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern P8Fade g_ovl_fade[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_target_get_pos(int, void *, int);
extern Ovl09158Obj *particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int full_life_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    int n;
    u8 *dat;
    int i;
    int delay = 0;

    g_ovl_ptr_5b14 = p + 0x40000;
    g_ovl_ptr_5b10 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5b10, 0x40000);
    n = g_ovl_hdr.count;
    ctx = g_ovl_ctx;
    dat = (n == 1) ? g_ovl_dat_0580 : g_ovl_dat_0568;
    for (i = 0; i < n; i++) {
        float pos[4];
        Ovl09158Obj *obj;
        u8 *q;
        effect_target_get_pos(i, pos, 0);
        obj = particle_mgr_start(mgr, ctx, 1, delay, 0.025f, 0, 0);
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y = pos[1] - 90.0f;
        obj->f64 += obj->f64;
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, dat);
        ctx->attachment = q;
        ctx++;
        particle_mgr_start(mgr, ctx, 0, delay + 22, 0.032f, 0, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y = pos[1] - 6.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        ctx++;
    }
    effect_screen_fade_gray_start(&g_ovl_fade[0], 8, 0, 1.0f, 0.33f);
    effect_screen_fade_gray_start(&g_ovl_fade[1], 16, (g_ovl_hdr.count - 1) * 15 + 46, 0.33f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
