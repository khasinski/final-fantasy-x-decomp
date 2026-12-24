/* Effect 09277 (Eye Drops): start function of the item effect. It plays the same particle part with its sounds at
 * every target, each one 15 frames after the one before; each copy applies the result of the item to its own target
 * on its frame 20. The effect ends when all particles are finished. */
#include "p8_particle_setup.h"
#include "ovl_msg_types.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 particle_apply_damage[];
extern u8 g_target_sound_cmds[];
extern OvlHdr g_targets;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int eye_drops_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int i;
    int delay = 0;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    for (i = 0; i < g_targets.count; i++) {
        P8PObj *ctx = &g_target_particles[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, delay, 20, particle_apply_damage, 0.15f);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 2);
        ctx->trans.v.y += 3.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_target_sound_cmds);
        ctx->attachment = q;
    }
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
