#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* 09296 task completion check (136 B). */

extern P8Motion g_ovl_dat_a;
extern unsigned char g_ovl_dat_b[];
extern void *g_ovl_cnt;


void death_hide_and_terminate_task(P8Task *task)
{
    int a = effect_motion_seq_update(&g_ovl_dat_a);
    int b = particle_mgr_update(g_ovl_dat_b, g_ovl_cnt);
    if (b == 1 && a == 1) {
        effect_target_set_visible_appear(-1, 0);
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
