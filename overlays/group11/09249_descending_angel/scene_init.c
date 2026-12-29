/* Effect 09249: an extra character model (12308) floats down above the first target with small sprites around it,
 * then all targets take the damage. The first two functions load the model; the start function sets up the particles
 * and the tasks. The main task darkens the scene, lowers the model by 50 units, fades it out and frees it. No command
 * record names this effect. */
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"
#include "scene_work.h"

extern u8 g_work_mem[];
extern u8 *D_01B062B4;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern void rising_actor_main_task(P8Task *);
extern void rising_actor_particles_task(P8Task *);

extern void rising_actor_work_init(void);

void rising_actor_load_start(void)
{
    effect_chr_load_start(12308);
}

s32 rising_actor_load_poll(void)
{
    return effect_chr_load_poll(12308) == 1;
}

s32 rising_actor_scene_init(void)
{
    u8 *work = g_work_mem;
    P8PppMgr *particles;
    P8Task *task;

    g_particle_heap_buf = work;
    g_ppp_packet_buf = work + 0x40000;
    g_shape_packet_buf = work + 0x140000;
    D_01B062B4 = work + 0x160000;
    g_scene_work = (AngelSceneWork *)(work + 0x1A8000);
    particles = &g_particle_mgr;
    particles->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    rising_actor_work_init();
    effect_set_map_color_mod(1);
    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);
    task = effect_task_alloc(rising_actor_main_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(work + 0x1A0000, 256);
    task = effect_task_alloc(rising_actor_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
