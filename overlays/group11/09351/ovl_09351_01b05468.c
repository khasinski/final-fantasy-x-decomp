#include "init_model_emitter.h"

extern ParticleScene9351 *D_01B0E828;
extern struct YiMesh1854D8 *D_01B0E82C;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void D_01B053E8(P8Task *);
extern void D_01B04738(P8Task *);

void ovl_09351_01b05468(void)
{
    ParticleScene9351 *scene = D_01B0E828;
    P8Task *task;

    yiRectToOMD_maketex(D_01B0E82C, scene->bounds.min, scene->bounds.max, 128,
                  0x201C8UL, 0x007F0000007F0000UL, 1.0f);
    InitModelEmitter(&scene->emitter, &scene->facing[1]);

    task = effect_task_alloc(D_01B053E8);
    effect_task_enqueue(task);
    scene->updateTask = task;

    task = effect_task_alloc(D_01B04738);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0;
    effect_task_enqueue(task);
}
