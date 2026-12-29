/* Shared 09128-family update step (136 B, PI/10). */
#include "shared/task/task_transition.h"

extern int g_screen_fade_in_remaining;
extern void *g_env_tri_packet_buf;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern void effect_task_terminate_after_delay(P8Task *);

extern void vu0_env_tri_add_rot(float, float);
extern void vu0_env_tri_set_pkt_buf(void *);
extern int particle_mgr_update(void *, void *);

void effect_env_tri_particles_task(P8Task *task)
{
    vu0_env_tri_add_rot(0.0f, 0.31415927f);
    vu0_env_tri_set_pkt_buf(g_env_tri_packet_buf);
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && g_screen_fade_in_remaining <= 0) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}
