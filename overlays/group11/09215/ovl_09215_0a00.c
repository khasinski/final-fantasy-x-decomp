#include "sequence.h"
#include "p8_particle_setup.h"
/* 09215 effect init (296 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern int g_ovl_6100;
extern Sequence g_ovl_6108;
extern void *g_ovl_ptr_9340;
extern P8PppMgr g_ovl_mgr;
extern void *g_ovl_ptr_9388;
extern void *g_ovl_ptr_938c;

extern void shape_draw_work_reset_packet(P8Task *);
extern void fn_ovl_0b58(P8Task *);
extern void burst_breath_main_task(P8Task *);
extern void effect_targets_sort_list(int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void simple_particle_pool_init(void *, int);

int burst_breath_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8Task *t;

    g_ovl_ptr_9388 = p;
    g_ovl_ptr_938c = p + 0x40000;
    g_ovl_ptr_9340 = p + 0x140000;
    effect_targets_sort_list(g_ovl_6100, 0);
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_9388, 0x40000);
    g_ovl_6108.motion.done = 1;
    g_ovl_6108.done = 0;
    g_ovl_6108.index = 0;
    g_ovl_6108.delay = 0;
    g_ovl_6108.phase = 0;
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    effect_task_enqueue(effect_task_alloc(fn_ovl_0b58));
    simple_particle_pool_init(p + 0x160000, 256);
    t = effect_task_alloc(burst_breath_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
