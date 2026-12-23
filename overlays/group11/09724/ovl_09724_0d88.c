#include "p8_types.h"
#include "externs.h"
/* 09724 main update (236 B). */

extern int g_ovl_52fc;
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
    add_angle(&g_ovl_ang, 0.15707963705062866f);
    vu0_env_tri_set_pkt_buf(g_ovl_ptr_5310);
    if (particle_mgr_update(g_ovl_mgr, g_ovl_ptr_7964) == 1 && g_ovl_52fc <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
