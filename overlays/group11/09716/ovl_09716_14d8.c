#include "p8_particle_setup.h"
#include "effect_script.h"
#include "p8_types.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern int g_targets[];
extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern int g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern u8 *g_scene_work;
extern u8 *g_caster_mdc;
extern u8 *g_caster_hsv_palette;
extern u8 g_effect_oef2_data[];

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void boss_hsv_death_work_init(void);
extern void boss_hsv_death_build_mdc(void);
extern void boss_hsv_death_init_hsv(void);
extern void particle_obj_pool_init(void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void boss_hsv_death_script_task(P8Task *);
extern void boss_hsv_death_particles_task(P8Task *);

int boss_hsv_death_scene_init(void)
{
    u8 *s1 = g_work_mem;
    int *p = g_targets;
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s1 + 0x40000;
    g_caster_mdc = s1 + 0x180000;
    g_caster_hsv_palette = s1 + 0x1C0000;
    g_scene_work = s1 + 0x1C6800;
    p[0] = 0x14;
    p[1] = 0;
    effect_targets_init_field(g_effect_id);

    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, s1, 0x40000);
    boss_hsv_death_work_init();
    boss_hsv_death_build_mdc();
    boss_hsv_death_init_hsv();
    particle_obj_pool_init(s1 + 0x1C4000, 0x20);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(boss_hsv_death_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    task = effect_task_alloc(boss_hsv_death_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}
