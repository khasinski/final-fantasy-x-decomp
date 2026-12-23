#include "effect_script.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0x130];
    int done;
} OvlWork9732;

extern int g_588[2];
extern int g_7810;
extern P8PppMgr g_7818;
extern void *g_7858;
extern void *g_785c;
extern EffectScript g_7860;
extern OvlWork9732 *g_78bc;
extern void *g_78c0;
extern void *g_794;
extern u8 g_heap_buf[];
extern u8 g_res_data[];
extern u8 g_hdr_40[];
extern EffectScriptWord g_528[];

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern void ovl_0c88(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void overpass_expl1_script_task(P8Task *task);
void overpass_expl1_particles_task(P8Task *);
void overpass_expl1_work_init(void);

int overpass_expl1_scene_init(void)
{
    u8 *p = g_heap_buf;
    P8PppMgr *mgr;
    P8Task *task;

    g_7858 = p;
    g_785c = p + 0x40000;
    g_78c0 = p + 0x140000;
    g_78bc = (OvlWork9732 *)(p + 0x170000);
    g_588[0] = 20;
    g_588[1] = 0;
    effect_targets_init_field(g_7810);
    mgr = &g_7818;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    particle_mgr_init(mgr, g_hdr_40, g_7858, 0x40000);
    overpass_expl1_work_init();
    effect_script_start(&g_7860, g_528);

    task = effect_task_alloc(overpass_expl1_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    animated_particle_pool_init(p + 0x160000, 0x200);

    task = effect_task_alloc(overpass_expl1_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void overpass_expl1_script_task(P8Task *task)
{
    OvlWork9732 *w = g_78bc;

    shape_draw_work_reset();
    g_794 = g_78c0;
    if (effect_script_run(&g_7860) == 1) {
        w->done = 1;
        ovl_0c88();
        effect_task_free(task);
    }
}

void overpass_expl1_particles_task(P8Task *task)
{
    OvlWork9732 *w = g_78bc;

    if (particle_mgr_update(&g_7818, g_785c) == 1 && w->done == 1) {
        MsEffectTerminate(g_7810);
    }
}

void overpass_expl1_work_init(void)
{
    g_78bc->done = 0;
}
