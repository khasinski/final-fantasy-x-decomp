#include "effect_script.h"
#include "p8_particle_setup.h"
/* 09733 init, script task, update task, and reset (456 B span / 448 B code, 4 funcs). */

typedef struct {
    u8 pad00[0x390];
    int done;
} Ovl09733Work;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_scene_script;
extern int g_ovl_arg0;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern Ovl09733Work *g_scene_work;
extern P8PppMgr g_ovl_mgr;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_script_run(EffectScript *);
extern void overpass_expl2_cleanup_stub(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void overpass_expl2_script_task(P8Task *task);
void overpass_expl2_particles_task(P8Task *);
void overpass_expl2_work_init(void);

int overpass_expl2_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    g_scene_work = (Ovl09733Work *)(p + 0x140000);
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    overpass_expl2_work_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    task = effect_task_alloc(overpass_expl2_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    task = effect_task_alloc(overpass_expl2_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void overpass_expl2_script_task(P8Task *task)
{
    Ovl09733Work *w = g_scene_work;

    if (effect_script_run(&g_scene_script) == 1) {
        w->done = 1;
        overpass_expl2_cleanup_stub();
        effect_task_free(task);
    }
}

void overpass_expl2_particles_task(P8Task *task)
{
    Ovl09733Work *w = g_scene_work;

    if (particle_mgr_update(&g_ovl_mgr, g_ppp_packet_buf) == 1 && w->done == 1) {
        MsEffectTerminate(g_ovl_arg0);
    }
}

void overpass_expl2_work_init(void)
{
    g_scene_work->done = 0;
}
