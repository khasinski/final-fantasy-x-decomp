#include "effect_script.h"
#include "p8_particle_setup.h"
/* 09411 main init (276 B, 09411 @ 0x01B00B00). */

typedef struct {
    int w00;
    int w04;
} StatePair;

extern u8 g_buf_bac0[];
extern int g_arg_7a20;
extern StatePair g_state_0608;
extern u8 *g_ptr_7f90;
extern u8 *g_ptr_7f94;
extern u8 *g_ptr_7f4c;
extern P8PppMgr g_mgr_7f50;
extern u8 g_buf_d740[];
extern u8 g_data_0040[];
extern EffectScript g_data_7ef0;
extern EffectScriptWord g_data_0590[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_init(void *, int);

int klikk_appear_scene_init(void)
{
    u8 *p = g_buf_bac0;
    P8Task *t;

    g_ptr_7f90 = p;
    g_ptr_7f94 = p + 0x40000;
    g_ptr_7f4c = p + 0x140000;
    g_state_0608.w00 = 0x14;
    g_state_0608.w04 = 0;
    effect_targets_init_field(g_arg_7a20);
    {
        P8PppMgr *mgr = &g_mgr_7f50;
        mgr->cfg = P8ParticleConfig(g_buf_d740, 0);
        particle_mgr_init(mgr, g_data_0040, g_ptr_7f90, 0x40000);
    }
    effect_script_start(&g_data_7ef0, g_data_0590);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    simple_particle_pool_init(p + 0x160000, 0x100);
    t = effect_task_alloc(effect_script_particles_poll);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
