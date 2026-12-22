#include "init_model_emitter.h"

extern ParticleScene9351 *D_01B0E828;
extern struct YiMesh1854D8 *D_01B0E82C;
extern P8Task *func_01B087B8(P8TaskFn);
extern void func_01B08980(P8Task *);
extern void D_01B053E8(P8Task *);
extern void D_01B04738(P8Task *);

void ovl_09351_01b05468(void)
{
    ParticleScene9351 *scene = D_01B0E828;
    P8Task *task;

    yiRectToOMD_maketex(D_01B0E82C, scene->bounds.min, scene->bounds.max, 128,
                  0x201C8UL, 0x007F0000007F0000UL, 1.0f);
    InitModelEmitter(&scene->emitter, &scene->facing[1]);

    task = func_01B087B8(D_01B053E8);
    func_01B08980(task);
    scene->updateTask = task;

    task = func_01B087B8(D_01B04738);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0;
    func_01B08980(task);
}
