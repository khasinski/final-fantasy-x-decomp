/* Effect 09409 (Pharaoh's Curse, Calamity and Curse under water): starts one particle effect with its sound at the
 * first target, a little above its attach point 6 and turned as the target is. The result of the command is applied
 * to all targets on frame 40, and the effect ends when the particles are finished. On land these commands use 09382. */
#include "shared/particle/particle_config.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particle;

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int curse_uw_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(mgr, &g_hit_particle, 0, 0.07f, 0, 40, effect_apply_damage_all);
    effect_target_get_pos(0, &g_hit_particle.trans.v.x, 1);
    g_hit_particle.rot.v.y = effect_target_get_yaw(0);
    g_hit_particle.trans.v.y -= 3.0f;
    p += 0x100000;
    effect_sound_seq_init(p, g_ovl_res, g_sound_cmds);
    g_hit_particle.attachment = p;
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
