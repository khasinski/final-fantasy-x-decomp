#include "p8_motion.h"
#include "p8_types.h"
/* Shared 09291/09703 task completion check (176 B, 2 containers). */

extern P8Motion g_ovl_dat_4e68;
extern int g_ovl_flag_68d0;
extern char g_ovl_mgr[];
extern void *g_ovl_ptr_691c;

extern int particle_mgr_update(void *, void *);
extern void effect_apply_damage(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_terminate_after_delay(P8Task *);

void effect_motion_particles_damage_on_end_task(P8Task *t)
{
    int r0 = particle_mgr_update(g_ovl_mgr, g_ovl_ptr_691c);
    int r1;

    if (r0 == 1 && g_ovl_flag_68d0 == 0) {
        effect_apply_damage(-5, 2);
        g_ovl_flag_68d0 = 1;
    }
    r1 = effect_motion_seq_update(&g_ovl_dat_4e68);
    if (r1 == 1 && r0 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
