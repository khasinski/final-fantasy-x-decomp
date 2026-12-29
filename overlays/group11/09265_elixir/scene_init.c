/* Effect 09265 (Elixir, Megalixir, Super Elixir, Final Elixir): start function of the item effects. It plays the same
 * particle part with its sounds at every target, each one 15 frames after the one before; each copy applies the
 * result of the item to its own target. The effect ends when all particles are finished. */
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"
/* 09265 effect initializer (412 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_target_sound_cmds[];
extern P8Targets g_ovl_hdr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];


int elixir_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int i;
    int delay = 0;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    for (i = 0; i < g_ovl_hdr.count; i++) {
        P8PObj *ctx = &g_target_particles[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, 0.2f, delay, 5, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 5);
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_target_sound_cmds);
        ctx->attachment = q;
    }
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
