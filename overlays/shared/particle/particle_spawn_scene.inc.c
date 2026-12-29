/* Start, script, particles and end of a scene that only starts particle objects from a table (09682, 09733). The includer
 * defines the names SPAWN_SCENE_* and the type SPAWN_SCENE_WORK. */
#include "shared/script/effect_script.h"
#include "particle_config.h"
#include "particle_spawn.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScript g_scene_script;
extern int g_ovl_arg0;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern SPAWN_SCENE_WORK *g_scene_work;
extern P8PppMgr g_ovl_mgr;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_script_run(EffectScript *);
extern void SPAWN_SCENE_CLEANUP(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void SPAWN_SCENE_SCRIPT_TASK(P8Task *task);
void SPAWN_SCENE_PARTICLES_TASK(P8Task *);
void SPAWN_SCENE_WORK_INIT(void);

int SPAWN_SCENE_INIT(void)
{
    u8 *mem = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ppp_packet_buf = mem + 0x40000;
    g_particle_heap_buf = mem;
    g_scene_work = (SPAWN_SCENE_WORK *)(mem + 0x140000);
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    SPAWN_SCENE_WORK_INIT();
    effect_script_start(&g_scene_script, g_scene_script_code);
    task = effect_task_alloc(SPAWN_SCENE_SCRIPT_TASK);
    task->group = 1;
    effect_task_enqueue(task);
    task = effect_task_alloc(SPAWN_SCENE_PARTICLES_TASK);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void SPAWN_SCENE_SCRIPT_TASK(P8Task *task)
{
    SPAWN_SCENE_WORK *work = g_scene_work;

    if (effect_script_run(&g_scene_script) == 1) {
        work->done = 1;
        SPAWN_SCENE_CLEANUP();
        effect_task_free(task);
    }
}

void SPAWN_SCENE_PARTICLES_TASK(P8Task *task)
{
    SPAWN_SCENE_WORK *work = g_scene_work;

    if (particle_mgr_update(&g_ovl_mgr, g_ppp_packet_buf) == 1 && work->done == 1) {
        MsEffectTerminate(g_ovl_arg0);
    }
}

void SPAWN_SCENE_WORK_INIT(void)
{
    g_scene_work->done = 0;
}
