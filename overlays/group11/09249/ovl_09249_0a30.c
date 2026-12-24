/* Effect 09249: an extra character model (12308) floats down above the first target with small sprites around it,
 * then all targets take the damage. The first two functions load the model; the start function sets up the particles
 * and the tasks. The main task darkens the scene, lowers the model by 50 units, fades it out and frees it. No command
 * record names this effect. */
#include "p8_particle_setup.h"

extern u8 g_work_mem[];
extern u8 *g_scene_work;
extern u8 *D_01B062B4;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void rising_actor_main_task(P8Task *);
extern void rising_actor_particles_task(P8Task *);

extern void effect_chr_load_start(s32);
extern s32 effect_chr_load_poll(s32);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void rising_actor_work_init(void);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, s32);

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
    u8 *s1 = g_work_mem;
    P8PppMgr *s0;
    P8Task *n;

    g_particle_heap_buf = s1;
    g_ppp_packet_buf = s1 + 0x40000;
    g_shape_packet_buf = s1 + 0x140000;
    D_01B062B4 = s1 + 0x160000;
    g_scene_work = s1 + 0x1A8000;
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    rising_actor_work_init();
    effect_set_map_color_mod(1);
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    n = effect_task_alloc(rising_actor_main_task);
    n->group = 1;
    effect_task_enqueue(n);
    animated_particle_pool_init(s1 + 0x1A0000, 256);
    n = effect_task_alloc(rising_actor_particles_task);
    n->group = 2;
    effect_task_enqueue(n);
    return 0;
}
