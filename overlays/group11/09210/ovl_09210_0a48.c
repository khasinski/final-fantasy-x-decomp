#include "p8_motion.h"
#include "p8_types.h"
/* Shared 09210/09352 task completion check with timer (160 B). */

extern int g_caster_hide_timer;
extern P8Motion g_ovl_dat_a;
extern unsigned char g_ovl_dat_b[];
extern int g_ovl_cnt;

extern void effect_target_set_visible(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, int);
extern void effect_task_terminate_after_delay(P8Task *);

void effect_motion_particles_hide_caster_task(P8Task *t)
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
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
