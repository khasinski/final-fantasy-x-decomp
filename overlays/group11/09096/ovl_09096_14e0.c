#include "p8_motion.h"
#include "task_transition.h"
#include "externs.h"

extern P8Motion g_caster_motion_seq;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_target_set_motion_speed(int, int);
extern void threaten_target_shake_step(void);
extern void effect_apply_damage(int, int);
extern void threaten_target_draw_blue_aura(void);
extern int MsVoiceStatus(void);
extern void threaten_target_restore_tex(void);
extern void effect_task_terminate_after_delay(P8Task *);

void threaten_main_task(P8Task *t)
{
    int done = effect_motion_seq_update(&g_caster_motion_seq);

    if (g_threaten_succeeded == 1) {
        if (g_target_delay_frames_left > 0) {
            if (--g_target_delay_frames_left == 0) {
                effect_target_set_motion_speed(0, 0);
            }
        } else {
            if (++g_threaten_frame >= 16) {
                threaten_target_shake_step();
            }
            if (g_threaten_frame == 70) {
                effect_apply_damage(-5, 0);
                effect_target_set_motion_speed(0, -1);
            }
        }
        threaten_target_draw_blue_aura();
    } else {
        if (g_target_delay_frames_left > 0) {
            if (--g_target_delay_frames_left == 0) {
                effect_apply_damage(-5, 0);
            }
        } else {
            g_threaten_frame = 101;
        }
    }

    if (done == 1 && g_threaten_frame >= 101) {
        g_threaten_frame = 100;
        if (g_voice_started == 1 && MsVoiceStatus() == 0) {
            if (g_threaten_succeeded == 1) {
                threaten_target_restore_tex();
                effect_target_set_draw_en_effect(0, 0);
            }
            SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
        }
    }
}
