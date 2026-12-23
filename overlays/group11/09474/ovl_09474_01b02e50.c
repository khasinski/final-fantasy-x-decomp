#include "p8_types.h"

typedef struct {
    u8 pad0[0xBD0];
    float vecBD0[4][4];
    float vecC10[4][4];
    u8 padC50[0x274];
    void *fEC4;
    u8 padEC8[0x10];
    int fED8;
} Ovl09474State_01b02e50;

extern Ovl09474State_01b02e50 *D_01B0A480;

extern void yojimbo_summon_draw_yuna_mdc_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

void yojimbo_summon_yuna_mdc_start(void) {
    Ovl09474State_01b02e50 *s = D_01B0A480;
    P8Task *h;
    s->vecBD0[3][0] = 0.0f;
    s->vecBD0[3][1] = 0.0f;
    s->vecBD0[3][2] = 0.0f;
    s->vecBD0[3][3] = 1.0f;
    s->vecC10[3][0] = 0.0f;
    s->vecC10[3][1] = 0.0f;
    s->vecC10[3][2] = 0.0f;
    s->vecC10[3][3] = 1.0f;
    s->fED8 = 100;
    h = effect_task_alloc(yojimbo_summon_draw_yuna_mdc_task);
    effect_task_enqueue(h);
    s->fEC4 = h;
}

void yojimbo_summon_yuna_mdc_stop(void) {
    Ovl09474State_01b02e50 *s = D_01B0A480;
    if (s->fEC4 != 0) {
        effect_task_free(s->fEC4);
        s->fEC4 = 0;
    }
}
