/* Effect 09172 (Protect, Light Curtain): init of the scene. It starts one particle part with its sounds on every
 * target, 15 frames apart, turned like the target and scaled to its height. Each part applies the command's result to
 * its target through a callback after 20 frames. The map is dimmed to half brightness until the last target has its
 * result. */
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void particle_apply_damage(P8PObj *);
extern u8 g_multi_target_sound_cmds[];
extern u8 g_single_target_sound_cmds[];
extern OvlHdr g_ovl_hdr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];
extern P8Fade g_screen_fades[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_height_scale(int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int protect_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int n;
    u8 *dat;
    int i;
    int delay = 0;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    n = g_ovl_hdr.count;
    dat = (n == 1) ? g_single_target_sound_cmds : g_multi_target_sound_cmds;
    for (i = 0; i < n; i++) {
        float s = effect_target_get_height_scale(i) * 0.12f;
        P8PObj *ctx = &g_target_particles[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, s, delay, 20, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->rot.v.y = effect_target_get_yaw(i);
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, dat);
        ctx->attachment = q;
    }
    effect_screen_fade_gray_start(&g_screen_fades[0], 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_screen_fades[1], 16, (g_ovl_hdr.count - 1) * 15 + 24, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
