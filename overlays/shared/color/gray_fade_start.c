#include "shared/sound/sound_and_fade.h"
/* Shared 09116-family fade color initializer & task starter (116 B, 91 containers). */

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_screen_fade_task(P8Task *);

void effect_screen_fade_gray_start(P8Fade *fade, float a, float b, int frames, int delay)
{
    P8Task *t;
    fade->changeBackground = 0;
    fade->start[2] = a;
    fade->start[1] = a;
    fade->start[0] = a;
    fade->start[3] = 1.0f;
    fade->end[2] = b;
    fade->end[1] = b;
    fade->end[0] = b;
    fade->end[3] = 1.0f;
    fade->delay = delay;
    fade->duration = frames;
    fade->remaining = frames;
    t = effect_task_alloc(effect_screen_fade_task);
    t->arg.work = fade;
    t->group = 1;
    effect_task_enqueue(t);
}
