#include "shared/particle/particle_config.h"
/* Shared 09076/09084/09092/09094 effect initializer (268 B, 4 containers). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void effect_apply_damage_all(P8PObj *);
extern u8 g_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particle;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int item_distiller_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;

    g_particle_heap_buf = p;
    {
        u8 *q;
        q = p + 0x40000;
        g_ppp_packet_buf = q;
    mgr = &g_ovl_mgr;
    }
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(mgr, &g_hit_particle, 0, DISTILLER_START_SCALE, 0, DISTILLER_START_ARG4, effect_apply_damage_all);
    effect_target_get_pos(0, &g_hit_particle.trans, 5);
    p += 0x140000;
    effect_sound_seq_init(p, g_ovl_res, g_sound_cmds);
    g_hit_particle.attachment = p;
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
