#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"

extern P8Motion g_caster_motion_seq;
extern int g_caster_hide_timer;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;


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
