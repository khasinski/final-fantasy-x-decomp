#include "p8_effects.h"
/* Shared 09193-family follower task spawner (80 B, ~35 containers). */

extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void fn_ovl_4f28(P8Task *);

void ovl_09193_4ed8(P8SoundFollower *obj, void *a1, P8SeqCmd *a2, int mode)
{
    P8Task *t;

    effect_sound_seq_init(&obj->sound, a1, a2);
    obj->mode = mode;
    obj->flags = 0;
    t = effect_task_alloc(fn_ovl_4f28);
    t->arg.work = obj;
    effect_task_enqueue(t);
}
