#include "p8_motion.h"
/* 09398 wait/transition task (220 B, 09398 @ 0x01B00E28). */

#include "task_transition.h"

extern int g_frames_to_arrival_motion;
extern int g_arrival_motion_started;
extern const P8MotCmd g_caster_arrival_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern void effect_task_terminate_after_delay(P8Task *);

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_caster_face_target(int, int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void bulldoze_main_task(P8Task *t)
{
    int r;

    if (g_frames_to_arrival_motion > 0) {
        g_frames_to_arrival_motion--;
        if (g_frames_to_arrival_motion == 0) {
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_arrival_motion_cmds);
            effect_caster_face_target(0, 10, 20);
            g_arrival_motion_started = 1;
        }
    }

    r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && g_arrival_motion_started == 1 && r == 1) {
        SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
    }
}
