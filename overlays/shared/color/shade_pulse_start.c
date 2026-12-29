/* Shared 09145-family color fade spawner (76 B). */
#include "shared/battle/effect_api.h"
#include "shared/target/target_shade_pulse.h"

extern void effect_target_shade_pulse_task(P8Task *);

void effect_target_shade_pulse_start(TargetShadePulse *pulse)
{
    P8Task *t;

    pulse->flags = 0;
    pulse->endR = 1.0f;
    pulse->endG = 1.0f;
    pulse->endB = 1.0f;
    t = effect_task_alloc(effect_target_shade_pulse_task);
    t->arg.work = pulse;
    effect_task_enqueue(t);
}
