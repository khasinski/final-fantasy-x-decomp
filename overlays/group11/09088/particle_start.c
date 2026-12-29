/* Effect 09088: plays one particle part (number 0 of the effect's archive) at the first target, at the height of the
 * target's attach point 6, and ends when the particles are finished. effect_simple_ovl_ready_poll calls this start
 * function once the textures are loaded and the battle code lets the effect begin. No command record names this
 * effect. */
#include "shared/particle/particle_config.h"
#include "shared/target/target_list_scene.h"


extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern void effect_poll_particles_and_terminate(P8Task *);
extern SceneParticle g_target_particle;
extern ParticleManager g_particle_mgr;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int effect_simple_single_particle_start(void)
{
    u8 *p = g_work_mem;
    ParticleManager *mgr = &g_particle_mgr;
    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_mgr_start(mgr, &g_target_particle, 0, 0.06f, 0, 0, 0);
    effect_target_get_pos(0, g_target_particle.translation, 1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
