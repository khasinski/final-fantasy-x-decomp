/* Shared 09128-family update step (136 B, PI/10). */
#include "task_transition.h"

extern int g_ovl_504c;
extern int g_ovl_5060;
extern u8 g_ovl_5068[];
extern int g_ovl_5444;
extern void effect_task_terminate_after_delay(P8Task *);

extern void vu0_env_tri_add_rot(float, float);
extern void vu0_env_tri_set_pkt_buf(int);
extern int particle_mgr_update(void *, int);

void effect_env_tri_particles_task(P8Task *a0)
{
    vu0_env_tri_add_rot(0.0f, 0.31415927f);
    vu0_env_tri_set_pkt_buf(g_ovl_5060);
    if (particle_mgr_update(g_ovl_5068, g_ovl_5444) == 1 && g_ovl_504c <= 0) {
        SetTaskCountdown(a0, 3, effect_task_terminate_after_delay);
    }
}
