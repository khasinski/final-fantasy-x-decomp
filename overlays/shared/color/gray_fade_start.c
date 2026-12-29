#include "shared/sound/sound_and_fade.h"
/* Shared 09116-family fade color initializer & task starter (116 B, 91 containers). */

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_screen_fade_task(P8Task *);

void effect_screen_fade_gray_start(P8Fade *f, float a, float b, int frames, int delay)
{
    P8Task *t;
    f->changeBackground = 0;
    f->start[2] = a;
    f->start[1] = a;
    f->start[0] = a;
    f->start[3] = 1.0f;
    f->end[2] = b;
    f->end[1] = b;
    f->end[0] = b;
    f->end[3] = 1.0f;
    f->delay = delay;
    f->duration = frames;
    f->remaining = frames;
    t = effect_task_alloc(effect_screen_fade_task);
    t->arg.work = f;
    t->group = 1;
    effect_task_enqueue(t);
}
