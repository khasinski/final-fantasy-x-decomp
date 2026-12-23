#include "p8_particle_setup.h"

extern u8 D_01B8E400[];
extern u8 *D_01B062B0;
extern u8 *D_01B062B4;
extern u8 *D_01B062B8;
extern P8PppMgr D_01B062C0;
extern u8 *D_01B06300;
extern u8 *D_01B06304;
extern u8 D_01B0BA10[];
extern u8 D_01B00040[];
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
    u8 *s1 = D_01B8E400;
    P8PppMgr *s0;
    P8Task *n;

    D_01B06300 = s1;
    D_01B06304 = s1 + 0x40000;
    D_01B062B8 = s1 + 0x140000;
    D_01B062B4 = s1 + 0x160000;
    D_01B062B0 = s1 + 0x1A8000;
    s0 = &D_01B062C0;
    s0->cfg = P8ParticleConfig(D_01B0BA10, 0);
    particle_mgr_init(s0, D_01B00040, D_01B06300, 0x40000);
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
