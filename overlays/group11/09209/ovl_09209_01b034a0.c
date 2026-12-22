#include "p8_types.h"

typedef struct {
    u8 pad00[0x6274];
    void *p6274;
    u8 pad6278[0x30];
    int w62A8;
} Ovl09209State_01b034a0;

extern Ovl09209State_01b034a0 *D_01B0BD58;

extern void func_01B02D20(void);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

void func_01B034A0(P8Task *task)
{
    func_01B02D20();
}

void func_01B034A8(void)
{
    Ovl09209State_01b034a0 *s = D_01B0BD58;

    s->w62A8 = 20;
    s->p6274 = effect_task_alloc(func_01B034A0);
    effect_task_enqueue(s->p6274);
}

void func_01B034E8(void)
{
    Ovl09209State_01b034a0 *s = D_01B0BD58;

    if (s->p6274 != 0) {
        effect_task_free(s->p6274);
        s->p6274 = 0;
    }
}
