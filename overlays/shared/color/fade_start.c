#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_api.h"
/* Shared 09116-family fade task starter (68 B, 91 containers). */

extern void effect_screen_fade_task(P8Task *);

void effect_screen_fade_start(P8Fade *fade, int frames)
{
    P8Task *t;
    fade->duration = frames;
    fade->remaining = frames;
    t = effect_task_alloc(effect_screen_fade_task);
    t->arg.work = fade;
    t->group = 1;
    effect_task_enqueue(t);
}
