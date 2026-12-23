#include "p8_motion.h"
#include "task_transition.h"
#include "externs.h"

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern u8 g_particle_mgr[];

extern int effect_motion_seq_update(P8Motion *);
extern void effect_sound_seq_update(void *);
extern void effect_vec_copy(void *, void *);
extern int particle_mgr_update(void *, void *);

void orb_death_main_task(P8Task *task)
{
    float pos[4];
    int a;
    int b;

    effect_target_get_pos(-1, pos, 0);
    effect_vec_copy(g_caster_sound_seq, pos);
    effect_sound_seq_update(g_caster_sound_seq);
    a = effect_motion_seq_update(&g_caster_motion_seq);
    b = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    if (b == 1 && a == 1) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}
