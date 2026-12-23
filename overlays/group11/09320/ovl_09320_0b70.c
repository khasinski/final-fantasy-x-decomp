#include "p8_motion.h"
#include "p8_types.h"
/* Shared effect wait/transition check (140 B; 09320 @ 0x01B00B70). */

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion D_01B050E8;
extern s32 D_01B05F9C;
extern u8 D_01B05FA0[];
extern u8 *D_01B064A4;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void effect_motion_particles_done_task(P8Task *a0)
{
    int r = effect_motion_seq_update(&D_01B050E8);
    if (particle_mgr_update(D_01B05FA0, D_01B064A4) == 1 && r == 1 && D_01B05F9C == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
