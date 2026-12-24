#include "sequence.h"
#include "p8_types.h"
/* 09215 main update (148 B). */

extern Sequence g_breath_sequence;
extern u8 g_ovl_mgr[];
extern void *g_ppp_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void burst_breath_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_breath_sequence.motion);

    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_breath_sequence.done == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
