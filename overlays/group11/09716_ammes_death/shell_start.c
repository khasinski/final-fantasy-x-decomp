#include "task_api.h"

extern void boss_hsv_death_uv_shell_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void boss_hsv_death_uv_shell_start(void)
{
    BossHsvDeathWork *v0 = g_scene_work;
    v0->shellScroll = 0.0f;
    v0->shellInFrames = 60;
    v0->shellInDuration = 60;
    v0->shellOutFrames = 500;
    v0->shellOutDuration = 500;
    effect_task_enqueue(effect_task_alloc(boss_hsv_death_uv_shell_task));
}
