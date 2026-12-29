/* Effect 09616 (Mighty Guard): init of the scene, also used by Mighty Wall and the Mighty G commands. For each
 * target, 15 frames after the one before, it starts one particle effect with a sound; after 20 frames the particle
 * applies the result of the command to that target. If the caster is in the party, every particle also makes the pad
 * vibrate. The effect ends when all particles are done. */
#include "shared/particle/particle_config.h"
#include "group11/09615_mighty_guard/effect_messages.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 particle_apply_damage[];
extern u8 g_sound_cmds[];
extern OvlHdr g_ovl_hdr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern int effect_target_is_party(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);
extern void mighty_guard_vibrate_cb(P8PObj *);

int mighty_guard_scene_init(void)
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
        particle_mgr_start(mgr, ctx, 0, 0.1f, delay, 20, particle_apply_damage);
        effect_target_get_pos(i, &ctx->trans.v.x, 0);
        ctx->rot.v.y = effect_target_get_yaw(i);
        ctx->offset.v.z = -6.0f;
        ctx->trans.v.y -= 13.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        if (effect_target_is_party(-1) == 1) {
            ctx->on_tick = mighty_guard_vibrate_cb;
        }
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_sound_cmds);
        ctx->attachment = q;
        delay += 15;
    }
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
