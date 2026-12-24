#include "p8_motion.h"
#include "p8_types.h"

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern s32 g_spray_arc_done;
extern u8 g_particle_mgr[];
extern u8 *g_ppp_packet_buf;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void toxic_spray_main_task(P8Task *a0)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_spray_arc_done == 1) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
