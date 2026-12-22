#include "p8_types.h"
/* Shared 09053-family helper (TU rank 243, 41 containers): poll pppcalc and switch callback. */
#include "p7_overlay.h"

void effect_task_terminate_after_delay(P8Task *);
extern u8 D_01B05BA8[];
extern int D_01B05E54;
int func_01B041E8(void *a, int b);

void effect_poll_particles_and_terminate(P8Task *t)
{
    if (func_01B041E8(D_01B05BA8, D_01B05E54) == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
