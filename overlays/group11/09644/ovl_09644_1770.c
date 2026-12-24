#include "yojimbo_scene.h"

extern void effect_task_free(void *);

void yojimbo_summon_petals_loop_stop(void)
{
    YojimboWork *w = g_scene;

    if (w->petalsTask != 0) {
        effect_task_free(w->petalsTask);
        w->petalsTask = 0;
    }
}
