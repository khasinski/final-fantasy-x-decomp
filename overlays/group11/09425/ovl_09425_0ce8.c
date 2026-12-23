#include "p8_motion.h"
#include "p8_types.h"
/* 09425 task completion check (156 B). */


extern P8Motion g_ovl_snd0;
extern P8Motion g_ovl_snd1;
extern char g_ovl_mgr[];
extern void *g_ovl_ptr_4b94;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void dual_fade_death_main_task(P8Task *t)
{
    int r0 = effect_motion_seq_update(&g_ovl_snd0);
    int r1 = effect_motion_seq_update(&g_ovl_snd1);
    int r2 = particle_mgr_update(g_ovl_mgr, g_ovl_ptr_4b94);

    if (r2 == 1 && r0 == 1 && r1 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
