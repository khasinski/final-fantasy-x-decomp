#include "p8_motion.h"
#include "p8_types.h"
/* 09296 task completion check (136 B). */

extern P8Motion g_ovl_dat_a;
extern unsigned char g_ovl_dat_b[];
extern int g_ovl_cnt;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, int);
extern void effect_target_set_visible_appear(int, int);
extern void effect_task_terminate_after_delay(P8Task *);

void death_hide_and_terminate_task(P8Task *t)
{
    int a = effect_motion_seq_update(&g_ovl_dat_a);
    int b = particle_mgr_update(g_ovl_dat_b, g_ovl_cnt);
    if (b == 1 && a == 1) {
        effect_target_set_visible_appear(-1, 0);
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
