#include "common.h"

typedef struct {
    u8 pad00[0xEC0];
    void *pEC0;
} Ovl09644Work_1770;

extern Ovl09644Work_1770 *D_01B08A90;

extern void effect_task_free(void *);

void yojimbo_summon_petals_loop_stop(void)
{
    Ovl09644Work_1770 *s0 = D_01B08A90;

    if (s0->pEC0 != 0) {
        effect_task_free(s0->pEC0);
        s0->pEC0 = 0;
    }
}
