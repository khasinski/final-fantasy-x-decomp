#include "p8_character_path.h"
/* 09463 wait/transition task (200 B, 09463 @ 0x01B00D58). */

#include "task_transition.h"

extern int g_timer_6630;
extern u8 g_data_6450[];
extern u8 g_data_6638[];
extern void *g_ptr_67b4;
extern u16 g_flags_6500;
extern int g_val_661c;
extern void effect_task_terminate_after_delay(P8Task *);

extern void effect_target_set_visible(int, int);
extern void effect_target_set_shade_color(int, int, float, float, float);
extern void effect_motion_seq_end(void *, int);
extern int particle_mgr_update(void *, void *);

void bomb_self_destruct_main_task(P8Task *t)
{
    if (g_timer_6630 > 0) {
        g_timer_6630--;
        if (g_timer_6630 == 0) {
            effect_target_set_visible(-1, 0);
            effect_target_set_shade_color(-1, 1, 1.0f, 1.0f, 1.0f);
            effect_motion_seq_end(g_data_6450, 1);
        }
    }

    if (particle_mgr_update(g_data_6638, g_ptr_67b4) == 1 && (g_flags_6500 & P8_PATH_COMPLETE) && g_val_661c <= 0) {
        SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
    }
}
