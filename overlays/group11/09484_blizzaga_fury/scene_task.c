#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "triangle_packets.h"
#include "shared/math/effect_interpolation.h"
/* 09484 main update (272 B). */

extern P8Motion g_caster_motion_seq;
extern int g_fade_in_frames_left;
extern u8 g_ovl_mgr[];

extern void effect_task_terminate_after_delay(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void vu0_env_tri_set_pkt_buf(void *);

void blizzaga_fury_main_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);

    wrap_angle(&g_env_tri_rot_y, 0.15707963705062866f);
    vu0_env_tri_set_pkt_buf(g_env_tri_packet_buf);
    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_fade_in_frames_left <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
