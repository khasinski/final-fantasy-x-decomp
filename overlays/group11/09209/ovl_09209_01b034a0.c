#include "p8_types.h"

typedef struct {
    u8 pad00[0x6274];
    void *p6274;
    u8 pad6278[0x30];
    int w62A8;
} Ovl09209State_01b034a0;

extern Ovl09209State_01b034a0 *g_scene_work;

extern void diamond_dust_draw_shiva_mdc(void);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

void diamond_dust_shiva_mdc_task(P8Task *task)
{
    diamond_dust_draw_shiva_mdc();
}

void diamond_dust_shiva_mdc_start(void)
{
    Ovl09209State_01b034a0 *s = g_scene_work;

    s->w62A8 = 20;
    s->p6274 = effect_task_alloc(diamond_dust_shiva_mdc_task);
    effect_task_enqueue(s->p6274);
}

void diamond_dust_shiva_mdc_stop(void)
{
    Ovl09209State_01b034a0 *s = g_scene_work;

    if (s->p6274 != 0) {
        effect_task_free(s->p6274);
        s->p6274 = 0;
    }
}
