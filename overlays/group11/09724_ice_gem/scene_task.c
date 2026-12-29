#include "shared/battle/effect_types.h"
#include "families/elemental_magic/triangle_state.h"
/* 09724 main update (236 B). */

extern int g_screen_fade_in_remaining;
extern u8 g_ovl_mgr[];

extern void effect_task_terminate_after_delay(P8Task *);
extern int particle_mgr_update(void *, void *);
extern void vu0_env_tri_set_pkt_buf(void *);

static inline void add_angle(float *p, float d)
{
    float ang = *p + d;
    if (ang > 3.1415927410125732f) {
        ang -= 6.2831854820251465f;
    } else if (ang < -3.1415927410125732f) {
        ang += 6.2831854820251465f;
    }
    *p = ang;
}

void icefall_main_task(P8Task *task)
{
    add_angle(&g_env_tri_rot_y, 0.15707963705062866f);
    vu0_env_tri_set_pkt_buf(g_env_tri_packet_buf);
    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && g_screen_fade_in_remaining <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
