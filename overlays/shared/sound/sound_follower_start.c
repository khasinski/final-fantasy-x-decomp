#include "sound_and_fade.h"
/* Shared 09193-family follower task spawner (80 B, ~35 containers). */

extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_sound_follower_task(P8Task *);

void effect_sound_follower_start(P8SoundFollower *obj, void *res, P8SeqCmd *commands, int mode)
{
    P8Task *task;

    effect_sound_seq_init(&obj->sound, res, commands);
    obj->mode = mode;
    obj->flags = 0;
    task = effect_task_alloc(effect_sound_follower_task);
    task->arg.work = obj;
    effect_task_enqueue(task);
}
