/* Shared 09145-family color fade task update (212 B). */
#include "shared/battle/effect_api.h"
#include "shared/target/target_shade_pulse.h"

void effect_target_shade_pulse_task(P8Task *task)
{
    TargetShadePulse *f = task->arg.work;

    if (f->shadeFadeDelay > 0) {
        f->shadeFadeDelay--;
    } else if (f->shadeFadeDelay == 0) {
        effect_target_set_shade_color(f->targetIndex, f->shadeR, f->shadeG, f->shadeB, f->shadeFadeFrames);
        f->shadeFadeDelay--;
    } else if (f->endFadeDelay > 0) {
        f->endFadeDelay--;
    } else if (f->endFadeDelay == 0) {
        effect_target_set_shade_color(f->targetIndex, f->endR, f->endG, f->endB, f->endFadeFrames);
        f->endWait = f->endFadeFrames;
        f->endFadeDelay--;
    } else if (f->endWait > 0) {
        f->endWait--;
    } else {
        f->flags |= 0x8000;
        effect_task_free(task);
    }
}
