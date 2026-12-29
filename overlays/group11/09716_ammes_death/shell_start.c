#include "task_api.h"

extern void boss_hsv_death_uv_shell_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void boss_hsv_death_uv_shell_start(void)
{
    BossHsvDeathWork *work = g_scene_work;
    work->shellScroll = 0.0f;
    work->shellInFrames = 60;
    work->shellInDuration = 60;
    work->shellOutFrames = 500;
    work->shellOutDuration = 500;
    effect_task_enqueue(effect_task_alloc(boss_hsv_death_uv_shell_task));
}
