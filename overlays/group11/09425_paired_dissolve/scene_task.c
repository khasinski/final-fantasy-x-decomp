#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
/* 09425 task completion check (156 B). */


extern P8Motion g_caster_motion_seq;
extern P8Motion g_target_motion_seq;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void dual_fade_death_main_task(P8Task *t)
{
    int motion0_done = effect_motion_seq_update(&g_caster_motion_seq);
    int motion1_done = effect_motion_seq_update(&g_target_motion_seq);
    int particles_done = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);

    if (particles_done == 1 && motion0_done == 1 && motion1_done == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
