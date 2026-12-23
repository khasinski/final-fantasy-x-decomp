/* Shared 09136-family update step (136 B, PI/20). */
#include "task_transition.h"

extern int g_ovl_51dc;
extern int g_ovl_51f0;
extern u8 g_ovl_51f8[];
extern int g_ovl_55d4;
extern void effect_task_terminate_after_delay(P8Task *);

extern void vu0_env_tri_add_rot(float, float);
extern void vu0_env_tri_set_pkt_buf(int);
extern int particle_mgr_update(void *, int);

void effect_env_tri_particles_task_slow(P8Task *a0)
{
    vu0_env_tri_add_rot(0.0f, 0.15707964f);
    vu0_env_tri_set_pkt_buf(g_ovl_51f0);
    if (particle_mgr_update(g_ovl_51f8, g_ovl_55d4) == 1 && g_ovl_51dc <= 0) {
        SetTaskCountdown(a0, 3, effect_task_terminate_after_delay);
    }
}
