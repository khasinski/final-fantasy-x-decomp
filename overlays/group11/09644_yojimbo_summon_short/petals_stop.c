#include "group11/09474_yojimbo_summon/yojimbo_scene.h"

extern void effect_task_free(void *);

void yojimbo_summon_petals_loop_stop(void)
{
    YojimboWork *work = g_scene;

    if (work->petalsTask != 0) {
        effect_task_free(work->petalsTask);
        work->petalsTask = 0;
    }
}
