#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* Shared 09210/09352 task completion check with timer (160 B). */

extern int g_caster_hide_timer;
extern P8Motion g_ovl_dat_a;
extern unsigned char g_ovl_dat_b[];
extern void *g_ovl_cnt;


void effect_motion_particles_hide_caster_task(P8Task *task)
{
    int a;
    int b;

    if (g_caster_hide_timer > 0) {
        g_caster_hide_timer--;
        if (g_caster_hide_timer <= 0) {
            effect_target_set_visible(-1, 0);
        }
    }
    a = effect_motion_seq_update(&g_ovl_dat_a);
    b = particle_mgr_update(g_ovl_dat_b, g_ovl_cnt);
    if (b == 1 && a == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
