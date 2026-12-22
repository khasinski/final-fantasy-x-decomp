#include "effect_script.h"
#include "p8_particle_setup.h"
/* 09733 init, script task, update task, and reset (456 B span / 448 B code, 4 funcs). */

typedef struct {
    u8 pad00[0x390];
    int done;
} Ovl09733Work;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern EffectScriptWord g_ovl_dat_06c0[];
extern EffectScript g_ovl_script;
extern int g_ovl_arg0;
extern void *g_ovl_ptr_6bd8;
extern void *g_ovl_ptr_6bdc;
extern Ovl09733Work *g_ovl_work;
extern P8PppMgr g_ovl_mgr;

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_script_run(EffectScript *);
extern void fn_ovl_0d78(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void ovl_09733_0c98(P8Task *task);
void ovl_09733_0d00(P8Task *);
void ovl_09733_0d68(void);

int ovl_09733_0bb0(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ovl_ptr_6bdc = p + 0x40000;
    g_ovl_ptr_6bd8 = p;
    g_ovl_work = (Ovl09733Work *)(p + 0x140000);
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6bd8, 0x40000);
    ovl_09733_0d68();
    effect_script_start(&g_ovl_script, g_ovl_dat_06c0);
    task = effect_task_alloc(ovl_09733_0c98);
    task->group = 1;
    effect_task_enqueue(task);
    task = effect_task_alloc(ovl_09733_0d00);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}

void ovl_09733_0c98(P8Task *task)
{
    Ovl09733Work *w = g_ovl_work;

    if (effect_script_run(&g_ovl_script) == 1) {
        w->done = 1;
        fn_ovl_0d78();
        effect_task_free(task);
    }
}

void ovl_09733_0d00(P8Task *task)
{
    Ovl09733Work *w = g_ovl_work;

    if (particle_mgr_update(&g_ovl_mgr, g_ovl_ptr_6bdc) == 1 && w->done == 1) {
        MsEffectTerminate(g_ovl_arg0);
    }
}

void ovl_09733_0d68(void)
{
    g_ovl_work->done = 0;
}
