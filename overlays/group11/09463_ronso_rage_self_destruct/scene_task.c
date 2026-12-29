#include "shared/character/character_path.h"
/* 09463 wait/transition task (200 B, 09463 @ 0x01B00D58). */

#include "shared/task/task_transition.h"

extern int g_detonation_timer;
extern u8 g_caster_path[];
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern u16 g_caster_path_flags;
extern int g_screen_fade_in_remaining;
extern void effect_task_terminate_after_delay(P8Task *);

extern void effect_target_set_visible(int, int);
extern void effect_target_set_shade_color(int, float, float, float, int);
extern void effect_motion_seq_end(void *, int);
extern int particle_mgr_update(void *, void *);

void bomb_self_destruct_main_task(P8Task *t)
{
    if (g_detonation_timer > 0) {
        g_detonation_timer--;
        if (g_detonation_timer == 0) {
            effect_target_set_visible(-1, 0);
            effect_target_set_shade_color(-1, 1.0f, 1.0f, 1.0f, 1);
            effect_motion_seq_end(g_caster_path, 1);
        }
    }

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && (g_caster_path_flags & P8_PATH_COMPLETE) && g_screen_fade_in_remaining <= 0) {
        SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
    }
}
