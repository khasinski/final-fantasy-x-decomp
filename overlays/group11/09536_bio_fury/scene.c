#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shade_pulse.h"
/* 09536 task completion check (160 B). */

extern P8Motion g_caster_motion_seq;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;
extern int g_screen_fade_in_frames_left;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void bio_fury_main_task(P8Task *t)
{
    int motion_done = effect_motion_seq_update(&g_caster_motion_seq);
    int particles_done = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);

    if (particles_done == 1 && motion_done == 1 && g_screen_fade_in_frames_left <= 0 && (g_last_target_shade_pulse->flags & 0x8000)) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
