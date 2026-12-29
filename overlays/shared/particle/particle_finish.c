#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* Shared effect wait/transition check (140 B; 09320 @ 0x01B00B70). */

extern P8Motion g_caster_motion_seq;
extern s32 g_finish_allowed;
extern u8 g_particle_mgr[];
extern u8 *g_ppp_packet_buf;


void effect_motion_particles_done_task(P8Task *task)
{
    int motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && motionDone == 1 && g_finish_allowed == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
