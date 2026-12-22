#include "trail_scene.h"
#include "externs.h"

extern s32 D_01B10474;

P8Task *func_01B0AC80(AnimatedParticleSlot *slots, s32 count) {
    s32 i;
    P8Task *task;

    D_01B10470 = slots;
    for (i = 0; i < count; i++) {
        slots->active = 0;
        slots++;
    }
    D_01B10474 = 0;
    D_01B10478 = count;
    D_01B1047C = 0;
    task = effect_task_alloc(func_01B0ADC8);
    effect_task_enqueue(task);
    return task;
}
