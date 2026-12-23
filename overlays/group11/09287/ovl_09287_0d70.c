#include "p8_motion.h"
#include "task_transition.h"

extern u8 D_01B069F8[];
extern void *D_01B06DD4;
extern P8Motion D_01B05FE8;
extern void effect_task_terminate_after_delay(P8Task *);

extern s32 particle_mgr_update(void *, void *);
extern int effect_motion_seq_update(P8Motion *);

void bash_charge_main_task(P8Task *s1)
{
    s32 s0 = particle_mgr_update(D_01B069F8, D_01B06DD4);
    s32 v1 = effect_motion_seq_update(&D_01B05FE8);

    if (v1 == 1 && s0 == 1) {
        SetTaskCountdown(s1, 3, effect_task_terminate_after_delay);
    }
}
