#include "shared/script/effect_script.h"
#include "shared/battle/effect_types.h"
/* Shared 09062-family task completion check (124 B). */

extern EffectScript g_motion_seq_or_script;
extern unsigned char g_ovl_dat_b[];
extern void *g_ovl_cnt;

extern int effect_seq_or_script_update(EffectScript *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void effect_script_particles_poll(P8Task *task)
{
    int a = effect_seq_or_script_update(&g_motion_seq_or_script);
    int b = particle_mgr_update(g_ovl_dat_b, g_ovl_cnt);
    if (b == 1 && a == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
