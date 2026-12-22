#include "init_model_emitter.h"

extern ParticleScene9649 *D_01B0B1F8;
extern struct YiMesh1854D8 *D_01B0B1FC;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void func_01B03288(P8Task *);
extern void func_01B025D0(P8Task *);

void func_01B03308(void)
{
    ParticleScene9649 *scene = D_01B0B1F8;
    P8Task *task;

    yiRectToOMD_maketex(D_01B0B1FC, scene->bounds.min, scene->bounds.max, 128,
                  0x201C8UL, 0x007F0000007F0000UL, 1.0f);
    InitModelEmitter(&scene->emitter, &scene->facing[1]);

    task = effect_task_alloc(func_01B03288);
    effect_task_enqueue(task);
    scene->updateTask = task;

    task = effect_task_alloc(func_01B025D0);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0;
    effect_task_enqueue(task);
}
