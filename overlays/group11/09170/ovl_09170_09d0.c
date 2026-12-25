/* Effect 09170 (Shell, Lunar Curtain, Mimic4): init of the scene. It starts one particle part with its sounds on
 * every target, 15 frames apart, scaled to the target's height; flying targets get a different part. Each part
 * applies the command's result to its target through a callback after 20 frames. The map is dimmed to half brightness
 * until the last target has its result. */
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
extern int effect_target_is_flying(int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern float effect_target_get_ground_y(int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int shell_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int n;
    u8 *dat;
    int i;
    int delay = 0;

    g_ppp_packet_buf = p + 0x50000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x50000);
    n = g_ovl_hdr.count;
    dat = (n == 1) ? g_single_target_sound_cmds : g_multi_target_sound_cmds;
    for (i = 0; i < n; i++) {
        float s = effect_target_get_height_scale(i) * 0.14f;
        P8PObj *ctx;
        u8 *q;
        float y;
        if (effect_target_is_flying(i) == 0) {
            ctx = &g_target_particles[i];
            particle_mgr_start(mgr, ctx, 0, s, delay, 20, particle_apply_damage);
            effect_target_get_pos(i, &ctx->trans.v.x, 5);
        } else {
            ctx = &g_target_particles[i];
            particle_mgr_start(mgr, ctx, 1, s, delay, 20, particle_apply_damage);
            effect_target_get_pos(i, &ctx->trans.v.x, 5);
        }
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x150000);
        effect_sound_seq_init(q, g_ovl_res, dat);
        ctx->attachment = q;
        y = effect_target_get_ground_y(i);
        ctx->trans.v.y += 10.0f;
        if (ctx->trans.v.y > y) {
            ctx->trans.v.y = y - 0.5f;
        }
        delay += 15;
    }
    effect_screen_fade_gray_start(&g_screen_fades[0], 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_screen_fades[1], 16, (g_ovl_hdr.count - 1) * 15 + 29, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
