#include "blur_track.h"
#include "p8_types.h"

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void fn_ovl_4e50(P8Task *);

void ovl_09343_4e08(BlurTrack *b, int dur) {
    P8Task *t;

    b->flags = 0;
    b->duration = dur;
    b->remaining = dur;
    t = effect_task_alloc(fn_ovl_4e50);
    t->arg.work = b;
    t->group = 1;
    effect_task_enqueue(t);
}
