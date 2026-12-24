#include "thors_hammer.h"

extern void thors_hammer_short_caster_task(EgoTaskCall *);

void thors_hammer_short_caster_start(ShortCaster *w, EgoChr *chr)
{
    ego_task_init(&w->task, thors_hammer_short_caster_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    ego_chr_play_motion_thunk(chr, 0xBC);
    w->chr = chr;
    w->stateFrames = 0;
    w->state = 0;
}
