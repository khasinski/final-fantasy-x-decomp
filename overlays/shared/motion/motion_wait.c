#include "motion_sequence.h"
#include "shared/battle/effect_types.h"
/* Shared 09486-family task completion check (140 B). */

extern P8Motion g_ovl_dat_a;
extern unsigned char g_ovl_dat_b[];
extern void *g_ovl_cnt; /* work memory of the particle programs, g_ppp_packet_buf elsewhere */
extern int g_screen_fade_in_frames_left;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void effect_motion_particles_wait_done_task(P8Task *task)
{
    int a = effect_motion_seq_update(&g_ovl_dat_a);
    int b = particle_mgr_update(g_ovl_dat_b, g_ovl_cnt);
    if (b == 1 && a == 1 && g_screen_fade_in_frames_left <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
