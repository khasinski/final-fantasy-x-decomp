#include "p8_motion.h"
#include "task_transition.h"
#include "externs.h"

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion D_01B06598;
extern u8 D_01B06728[];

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
    effect_vec_copy(D_01B066D0, pos);
    effect_sound_seq_update(D_01B066D0);
    a = effect_motion_seq_update(&D_01B06598);
    b = particle_mgr_update(D_01B06728, D_01B069D4);
    if (b == 1 && a == 1) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}
