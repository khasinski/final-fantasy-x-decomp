#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "vibration_timing.h"

extern P8Motion g_caster_motion_seq;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;
extern char g_ovl_res[];

extern void effect_task_terminate_after_delay(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_vibrate_stream_play(void *, int, int);
extern int particle_mgr_update(void *, void *);

void sonic_wings_main_task(P8Task *t) {
    int r0;
    int r1;

    if (g_first_vibrate_delay_frames > 0) {
        g_first_vibrate_delay_frames--;
        if (g_first_vibrate_delay_frames == 0) {
            effect_vibrate_stream_play(g_ovl_res, 0, 0);
        }
    }
    if (g_hit_vibrate_delay_frames > 0) {
        g_hit_vibrate_delay_frames--;
        if (g_hit_vibrate_delay_frames == 0) {
            effect_vibrate_stream_play(g_ovl_res, 0, 1);
        }
    }
    r0 = effect_motion_seq_update(&g_caster_motion_seq);
    r1 = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
    if (r1 == 1 && r0 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
