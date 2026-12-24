#include "p8_motion.h"
#include "scene.h"
#include "externs.h"

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern VoodooWork *g_scene_work;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void voodoo_main_task(P8Task *a0)
{
    int r1 = effect_motion_seq_update(&g_caster_motion_seq);
    int r2 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (r2 == 1 && r1 == 1 && g_scene_work->finished == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
