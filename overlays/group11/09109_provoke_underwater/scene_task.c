#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "group11/09097_provoke/provoke_scene_globals.h"
/* 09109 wait/finish task (176 B, 09109 @ 0x01B00738). */

extern P8Motion g_caster_motion_seq;
extern int g_provoke_succeeded;

extern int effect_motion_seq_update(P8Motion *);
extern int animated_particle_pool_get_active_count(void);
extern void effect_task_terminate_after_delay(P8Task *);

void provoke_uw_main_task(P8Task *t)
{
    int done;

    if (effect_motion_seq_update(&g_caster_motion_seq) != 1) {
        return;
    }
    done = 0;
    if (g_provoke_succeeded == 1) {
        if (g_target_shade_pulse_flags & 0x8000) {
            if (animated_particle_pool_get_active_count() == 0) {
                done = 1;
            }
        }
    } else {
        done = 1;
    }
    if (done == 1) {
        effect_target_set_motion_speed(0, -1);
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
