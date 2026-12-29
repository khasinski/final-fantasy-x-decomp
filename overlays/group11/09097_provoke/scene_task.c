#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
/* 09097 wait/finish task (224 B, 09097 @ 0x01B007D8). */

extern P8Motion g_caster_motion_seq;
extern int g_provoke_succeeded;
extern int g_voice_started;
extern u16 g_target_shade_pulse_flags;

extern int effect_motion_seq_update(P8Motion *);
extern int animated_particle_pool_get_active_count(void);
extern int effect_get_caster_chr_id(void);
extern int MsVoiceStatus(void);
extern void effect_target_set_motion_speed(int, int);
extern void effect_task_terminate_after_delay(P8Task *);

void provoke_main_task(P8Task *t)
{
    int done1;
    int done2;

    if (effect_motion_seq_update(&g_caster_motion_seq) != 1) {
        return;
    }
    done1 = 0;
    if (g_provoke_succeeded == 1) {
        if (g_target_shade_pulse_flags & 0x8000) {
            if (animated_particle_pool_get_active_count() == 0) {
                done1 = 1;
            }
        }
    } else {
        done1 = 1;
    }
    if (done1 == 1) {
        done2 = 1;
        if (effect_get_caster_chr_id() == 0) {
            if (g_voice_started == 0) {
                done2 = 0;
            }
            if (MsVoiceStatus() != 0) {
                done2 = 0;
            }
        }
        if (done2 == 1) {
            effect_target_set_motion_speed(0, -1);
            t->arg.value = 3;
            t->top->fn = effect_task_terminate_after_delay;
        }
    }
}
