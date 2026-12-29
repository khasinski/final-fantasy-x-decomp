#include "shared/motion/motion_sequence.h"
#include "scene.h"
#include "particle_buffers.h"
#include "shared/battle/effect_api.h"

extern P8Motion g_caster_motion_seq;
extern VoodooWork *g_scene_work;


void voodoo_main_task(P8Task *task)
{
    int r1 = effect_motion_seq_update(&g_caster_motion_seq);
    int r2 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (r2 == 1 && r1 == 1 && g_scene_work->finished == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
