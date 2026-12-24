#include "vector_ops.h"
#include "yojimbo_scene.h"

extern P8PObj *particle_obj_pool_alloc(void);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

void yojimbo_summon_petals_loop_task(P8Task *task)
{
    YojimboWork *w = g_scene;
    P8PObj *petals;

    if (--w->petalsFrames > 0) {
        return;
    }
    w->petalsFrames = 100;

    petals = particle_obj_pool_alloc();
    if (petals != 0) {
        particle_mgr_start(&g_particle_mgr, petals, 1, 0, 0, 0, 0.01f);
        copy_vec(&petals->trans, &w->origin);
        petals->rot.f[1] = w->yaw;

        petals = particle_obj_pool_alloc();
        if (petals != 0) {
            particle_mgr_start(&g_particle_mgr, petals, 0, 0, 0, 0, 0.02f);
            copy_vec(&petals->trans, &w->origin);
            petals->rot.f[1] = w->yaw;
        }
    }
}

void yojimbo_summon_petals_loop_start(void)
{
    YojimboWork *w = g_scene;
    P8Task *task;

    w->petalsFrames = 1;
    task = effect_task_alloc(yojimbo_summon_petals_loop_task);
    task->group = 1;
    effect_task_enqueue(task);
    w->petalsTask = task;
}

void yojimbo_summon_petals_loop_stop(void)
{
    YojimboWork *w = g_scene;

    if (w->petalsTask != 0) {
        effect_task_free(w->petalsTask);
        w->petalsTask = 0;
    }
}
