#include "p8_motion.h"
#include "task_transition.h"
#include "externs.h"

extern P8Motion D_01B053E8;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_target_set_motion_speed(int, int);
extern void func_01B017D8(void);
extern void effect_apply_damage(int, int);
extern void func_01B016B8(void);
extern void func_01B01670(void);
extern void effect_task_terminate_after_delay(P8Task *);

void ovl_09108_1488(P8Task *t)
{
    int done = effect_motion_seq_update(&D_01B053E8);

    if (D_01B0548C == 1) {
        if (D_01B05488 > 0) {
            if (--D_01B05488 == 0) {
                effect_target_set_motion_speed(0, 0);
            }
        } else {
            if (++D_01B05484 >= 16) {
                func_01B017D8();
            }
            if (D_01B05484 == 70) {
                effect_apply_damage(-5, 0);
                effect_target_set_motion_speed(0, -1);
            }
        }
        func_01B016B8();
    } else {
        if (D_01B05488 > 0) {
            if (--D_01B05488 == 0) {
                effect_apply_damage(-5, 0);
            }
        } else {
            D_01B05484 = 101;
        }
    }

    if (done == 1 && D_01B05484 >= 101) {
        if (D_01B0548C == 1) {
            func_01B01670();
            effect_target_set_draw_en_effect(0, 0);
        }
        SetTaskCountdown(t, 3, effect_task_terminate_after_delay);
    }
}
