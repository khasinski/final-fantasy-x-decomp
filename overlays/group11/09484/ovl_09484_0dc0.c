#include "p8_motion.h"
#include "p8_types.h"
#include "externs.h"
/* 09484 main update (272 B). */

extern P8Motion g_ovl_52e8;
extern int g_ovl_537c;
extern u8 g_ovl_mgr[];

extern void effect_task_terminate_after_delay(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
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

void blizzaga_fury_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_ovl_52e8);

    add_angle(&g_ovl_ang, 0.15707963705062866f);
    vu0_env_tri_set_pkt_buf(g_ovl_ptr_5390);
    if (particle_mgr_update(g_ovl_mgr, g_ovl_ptr_79e4) == 1 && r == 1 && g_ovl_537c <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
