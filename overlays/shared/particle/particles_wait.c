#include "shared/battle/effect_types.h"
/* Shared 09053-family helper (TU rank 243, 41 containers): poll pppcalc and switch callback. */
#include "shared/target/effect_targets.h"

void effect_task_terminate_after_delay(P8Task *);
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
int particle_mgr_update(void *a, void *b);

void effect_poll_particles_and_terminate(P8Task *task)
{
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
