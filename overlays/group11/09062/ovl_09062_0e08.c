#include "effect_script.h"
#include "p8_types.h"
/* Shared 09062-family task completion check (124 B). */

extern EffectScript g_ovl_dat_a;
extern unsigned char g_ovl_dat_b[];
extern int g_ovl_cnt;

extern int fn_ovl_3520(EffectScript *);
extern int particle_mgr_update(void *, int);
extern void effect_task_terminate_after_delay(P8Task *);

void effect_script_particles_poll(P8Task *t)
{
    int a = fn_ovl_3520(&g_ovl_dat_a);
    int b = particle_mgr_update(g_ovl_dat_b, g_ovl_cnt);
    if (b == 1 && a == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
