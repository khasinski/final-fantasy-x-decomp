/* Effect 09165 (Esuna, underwater; also Remedy): starts the scene once the battle code lets the effect begin. Every
 * target gets a particle part at its body and a sound list, each target 15 frames after the one before, and its own
 * result at particle frame 20. The map is dimmed to half brightness and comes back after the last target has started.
 * The version for dry land, 09164, puts the particles on the ground. */
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void particle_apply_damage(P8PObj *);
extern u8 g_target_sound_cmds[];
extern OvlHdr g_targets;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];
extern P8Fade g_screen_fades[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int esuna_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int i;
    int delay;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    i = 0;
    delay = 0;
    if (g_targets.count > 0) {
        do {
            P8PObj *ctx = &g_target_particles[i];
            u8 *q;
            particle_mgr_start(mgr, ctx, 0, 0.2f, delay, 20, particle_apply_damage);
            delay += 15;
            effect_target_get_pos(i, &ctx->trans.v.x, 5);
            ctx->param.chr = effect_target_get_chr_id(i);
            q = p + ((i << 6) + 0x140000);
            effect_sound_seq_init(q, g_ovl_res, g_target_sound_cmds);
            ctx->attachment = q;
            i++;
        } while (i < g_targets.count);
    }
    effect_screen_fade_gray_start(&g_screen_fades[0], 8, 0, 1.0f, 0.5f);
    effect_screen_fade_gray_start(&g_screen_fades[1], 16, (g_targets.count - 1) * 15 + 24, 0.5f, 1.0f);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
