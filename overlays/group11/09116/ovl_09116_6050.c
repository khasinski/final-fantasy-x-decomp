#include "p8_effects.h"
/* Shared 09116-family fade task starter (68 B, 91 containers). */

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void fn_ovl_cb(P8Task *);

void ovl_09116_6050(P8Fade *f, int frames)
{
    P8Task *t;
    f->duration = frames;
    f->remaining = frames;
    t = effect_task_alloc(fn_ovl_cb);
    t->arg.work = f;
    t->group = 1;
    effect_task_enqueue(t);
}
