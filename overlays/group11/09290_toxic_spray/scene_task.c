#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"

extern P8Motion g_caster_motion_seq;
extern s32 g_spray_arc_done;
extern u8 g_particle_mgr[];
extern u8 *g_ppp_packet_buf;


void toxic_spray_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_spray_arc_done == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
