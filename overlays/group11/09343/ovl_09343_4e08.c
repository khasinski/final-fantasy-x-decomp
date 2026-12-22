#include "blur_track.h"
#include "p8_types.h"

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_screen_blur_task(P8Task *);

void effect_screen_blur_start(BlurTrack *b, int dur) {
    P8Task *t;

    b->flags = 0;
    b->duration = dur;
    b->remaining = dur;
    t = effect_task_alloc(effect_screen_blur_task);
    t->arg.work = b;
    t->group = 1;
    effect_task_enqueue(t);
}
