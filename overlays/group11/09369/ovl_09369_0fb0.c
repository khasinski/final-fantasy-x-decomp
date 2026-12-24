#include "p8_motion.h"
#include "p8_types.h"

extern P8Motion g_caster_motion_seq;
extern int g_caster_hide_timer;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_target_bindeff_off(int);
extern void effect_target_set_visible(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void boss_flash_death_main_task(P8Task *t) {
    int r0;
    int r1;

    if (g_caster_hide_timer > 0) {
        g_caster_hide_timer--;
        if (g_caster_hide_timer == 0) {
            effect_target_set_visible(-1, 0);
            effect_target_bindeff_off(-1);
        }
    }
    r0 = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
    r1 = effect_motion_seq_update(&g_caster_motion_seq);
    if (r1 == 1 && r0 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
