#include "shared/motion/motion_sequence.h"
#include "shared/task/task_transition.h"
#include "scene_state.h"
#include "shared/battle/effect_api.h"

extern P8Motion g_caster_motion_seq;
extern u8 g_particle_mgr[];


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
