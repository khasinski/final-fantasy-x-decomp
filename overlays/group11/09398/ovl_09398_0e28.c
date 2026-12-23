#include "p8_motion.h"
/* 09398 wait/transition task (220 B, 09398 @ 0x01B00E28). */

#include "task_transition.h"

extern int g_timer_6480;
extern int g_flag_6484;
extern const P8MotCmd g_data_0618[];
extern P8Motion g_data_6338;
extern u8 g_data_6490[];
extern void *g_ptr_6864;
extern void effect_task_terminate_after_delay(P8Task *);

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_caster_face_target(int, int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void bulldoze_main_task(P8Task *t)
{
    int r;

    if (g_timer_6480 > 0) {
        g_timer_6480--;
        if (g_timer_6480 == 0) {
            effect_motion_seq_init(-1, &g_data_6338, g_data_0618);
            effect_caster_face_target(0, 10, 20);
            g_flag_6484 = 1;
        }
    }

    r = effect_motion_seq_update(&g_data_6338);
    if (particle_mgr_update(g_data_6490, g_ptr_6864) == 1 && g_flag_6484 == 1 && r == 1) {
        SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
    }
}
