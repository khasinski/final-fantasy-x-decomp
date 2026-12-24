#include "p8_types.h"

typedef struct {
    u8 pad00[0xEC0];
    P8Task *pEC0;
    u8 padEC4[0x10];
    int wED4;
} Ovl09644Work_1710;

extern void yojimbo_summon_petals_loop_task(P8Task *);
extern Ovl09644Work_1710 *g_scene;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void yojimbo_summon_petals_loop_start(void)
{
    Ovl09644Work_1710 *s2 = g_scene;
    P8Task *s0;

    s2->wED4 = 1;
    s0 = effect_task_alloc(yojimbo_summon_petals_loop_task);
    s0->group = 1;
    effect_task_enqueue(s0);
    s2->pEC0 = s0;
}
