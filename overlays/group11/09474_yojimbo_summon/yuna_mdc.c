#include "shared/yojimbo_scene.h"

extern void yojimbo_summon_draw_yuna_mdc_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

void yojimbo_summon_yuna_mdc_start(void) {
    YojimboWork *s = g_scene;
    P8Task *task;
    s->lightPositions[3][0] = 0.0f;
    s->lightPositions[3][1] = 0.0f;
    s->lightPositions[3][2] = 0.0f;
    s->lightPositions[3][3] = 1.0f;
    s->lightColors[3][0] = 0.0f;
    s->lightColors[3][1] = 0.0f;
    s->lightColors[3][2] = 0.0f;
    s->lightColors[3][3] = 1.0f;
    s->yunaFadeFrames = 100;
    task = effect_task_alloc(yojimbo_summon_draw_yuna_mdc_task);
    effect_task_enqueue(task);
    s->yunaMdcTask = task;
}

void yojimbo_summon_yuna_mdc_stop(void) {
    YojimboWork *s = g_scene;
    if (s->yunaMdcTask != 0) {
        effect_task_free(s->yunaMdcTask);
        s->yunaMdcTask = 0;
    }
}
