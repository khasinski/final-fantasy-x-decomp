#include "p8_motion.h"
#include "task_transition.h"

extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern P8Motion g_caster_motion_seq;
extern void effect_task_terminate_after_delay(P8Task *);

extern s32 particle_mgr_update(void *, void *);
extern int effect_motion_seq_update(P8Motion *);

void bash_charge_main_task(P8Task *s1)
{
    s32 s0 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    s32 v1 = effect_motion_seq_update(&g_caster_motion_seq);

    if (v1 == 1 && s0 == 1) {
        SetTaskCountdown(s1, 3, effect_task_terminate_after_delay);
    }
}
