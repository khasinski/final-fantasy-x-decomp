#include "init_model_emitter.h"

extern ParticleScene9649 *D_01B0B1F8;
extern struct YiMesh1854D8 *D_01B0B1FC;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void hellfire_slab_emitter_task(P8Task *);
extern void func_01B025D0(P8Task *);

void hellfire_slab_emitter_start(void)
{
    ParticleScene9649 *scene = D_01B0B1F8;
    P8Task *task;

    yiRectToOMD_maketex(D_01B0B1FC, scene->bounds.min, scene->bounds.max, 128,
                  0x201C8UL, 0x007F0000007F0000UL, 1.0f);
    InitModelEmitter(&scene->emitter, &scene->facing[1]);

    task = effect_task_alloc(hellfire_slab_emitter_task);
    effect_task_enqueue(task);
    scene->updateTask = task;

    task = effect_task_alloc(func_01B025D0);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0;
    effect_task_enqueue(task);
}
