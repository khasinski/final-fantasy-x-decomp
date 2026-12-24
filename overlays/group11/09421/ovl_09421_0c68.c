#include "p8_motion.h"
#include "p8_types.h"
/* 09421 main update (148 B). */

extern P8Motion g_motion_seq;
extern u8 g_ovl_mgr[];
extern void *g_ppp_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern int animated_particle_pool_get_active_count(void);

void pollen_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_motion_seq);

    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && animated_particle_pool_get_active_count() == 0 && r == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
