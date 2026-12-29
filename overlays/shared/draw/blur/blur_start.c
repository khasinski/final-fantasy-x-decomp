#include "blur_track.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"

extern void effect_screen_blur_task(P8Task *);

void effect_screen_blur_start(void *arg, int dur) {
    BlurTrack *b = arg;
    P8Task *t;

    b->flags = 0;
    b->duration = dur;
    b->remaining = dur;
    t = effect_task_alloc(effect_screen_blur_task);
    t->arg.work = b;
    t->group = 1;
    effect_task_enqueue(t);
}
