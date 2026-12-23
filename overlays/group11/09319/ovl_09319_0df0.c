#include "p8_motion.h"
#include "p8_types.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x110];
    s32 w110;
} State9319_09319_0df0;

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion D_01B056C8;
extern State9319_09319_0df0 *D_01B056EC;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void voodoo_main_task(P8Task *a0)
{
    int r1 = effect_motion_seq_update(&D_01B056C8);
    int r2 = particle_mgr_update(D_01B056F8, D_01B05C04);

    if (r2 == 1 && r1 == 1 && D_01B056EC->w110 == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
