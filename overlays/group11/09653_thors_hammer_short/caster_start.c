#include "group11/09199_thors_hammer/thors_hammer_short_scene_work.h"

extern void thors_hammer_short_caster_task(EgoTaskCall *);

void thors_hammer_short_caster_start(ShortCaster *work, EgoChr *chr)
{
    ego_task_init(&work->task, thors_hammer_short_caster_task, work);
    ego_task_push_back(&g_task_tag, &work->task);
    ego_chr_play_motion_thunk(chr, 0xBC);
    work->chr = chr;
    work->stateFrames = 0;
    work->state = 0;
}
