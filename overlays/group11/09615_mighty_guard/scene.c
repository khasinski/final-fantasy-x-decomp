/* Effect 09615 (Mighty Guard): init of the scene for two commands of that name (405B, 60A4). For each target, 15
 * frames after the one before, it starts one particle effect with a sound, turned with the target. Each particle
 * applies the result of the command to its own target after 20 frames, and the effect ends when all particles are
 * done. 09616 is the version with smaller particles. */
#include "shared/particle/particle_config.h"
#include "shared/effect_messages.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 particle_apply_damage[];
extern u8 g_sound_cmds[];
extern OvlHdr g_targets;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int enemy_mighty_guard_scene_init(void)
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
        particle_mgr_start(mgr, ctx, 0, 0.22f, delay, 20, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 0);
        ctx->rot.v.y = effect_target_get_yaw(i);
        ctx->offset.v.z = -25.0f;
        ctx->trans.v.y -= 35.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_sound_cmds);
        ctx->attachment = q;
    }
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
