#include "p8_motion.h"
#include "task_transition.h"
#include "externs.h"

extern P8Motion D_01B054A8;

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
    int done = effect_motion_seq_update(&D_01B054A8);

    if (D_01B05550 == 1) {
        if (D_01B05548 > 0) {
            if (--D_01B05548 == 0) {
                effect_target_set_motion_speed(0, 0);
            }
        } else {
            if (++D_01B05544 >= 16) {
                threaten_target_shake_step();
            }
            if (D_01B05544 == 70) {
                effect_apply_damage(-5, 0);
                effect_target_set_motion_speed(0, -1);
            }
        }
        threaten_target_draw_blue_aura();
    } else {
        if (D_01B05548 > 0) {
            if (--D_01B05548 == 0) {
                effect_apply_damage(-5, 0);
            }
        } else {
            D_01B05544 = 101;
        }
    }

    if (done == 1 && D_01B05544 >= 101) {
        D_01B05544 = 100;
        if (D_01B0554C == 1 && MsVoiceStatus() == 0) {
            if (D_01B05550 == 1) {
                threaten_target_restore_tex();
                effect_target_set_draw_en_effect(0, 0);
            }
            SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
        }
    }
}
