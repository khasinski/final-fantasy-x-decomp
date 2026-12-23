#include "p8_motion.h"
#include "p8_types.h"

extern P8Motion g_ovl_dat_5628;
extern int g_ovl_t0;
extern char g_ovl_mgr[];
extern void *g_ovl_ptr_62d4;

extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_target_bindeff_off(int);
extern void effect_target_set_visible(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void boss_flash_death_main_task(P8Task *t) {
    int r0;
    int r1;

    if (g_ovl_t0 > 0) {
        g_ovl_t0--;
        if (g_ovl_t0 == 0) {
            effect_target_set_visible(-1, 0);
            effect_target_bindeff_off(-1);
        }
    }
    r0 = particle_mgr_update(g_ovl_mgr, g_ovl_ptr_62d4);
    r1 = effect_motion_seq_update(&g_ovl_dat_5628);
    if (r1 == 1 && r0 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
