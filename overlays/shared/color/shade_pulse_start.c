/* Shared 09145-family color fade spawner (76 B). */
#include "shared/battle/effect_api.h"
#include "shared/target/target_shade_pulse.h"

extern void effect_target_shade_pulse_task(P8Task *);

void effect_target_shade_pulse_start(TargetShadePulse *f)
{
    P8Task *t;

    f->flags = 0;
    f->endR = 1.0f;
    f->endG = 1.0f;
    f->endB = 1.0f;
    t = effect_task_alloc(effect_target_shade_pulse_task);
    t->arg.work = f;
    effect_task_enqueue(t);
}
