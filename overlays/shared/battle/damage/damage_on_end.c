#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* Shared 09291/09703 task completion check (176 B, 2 containers). */

extern P8Motion g_caster_motion_seq;
extern int g_damage_applied;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;


void effect_motion_particles_damage_on_end_task(P8Task *task)
{
    int r0 = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
    int r1;

    if (r0 == 1 && g_damage_applied == 0) {
        effect_apply_damage(-5, 2);
        g_damage_applied = 1;
    }
    r1 = effect_motion_seq_update(&g_caster_motion_seq);
    if (r1 == 1 && r0 == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
