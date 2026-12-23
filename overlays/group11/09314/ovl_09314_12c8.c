#include "p8_motion.h"
#include "effect_script.h"
#include "task_transition.h"

extern P8Motion D_01B08468;
extern EffectScript D_01B08408;
extern u8 D_01B085F8[];
extern void *D_01B089D4;
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern s32 effect_script_run(EffectScript *);
extern s32 particle_mgr_update(void *, void *);

void mana_beam_main_task(P8Task *s2)
{
    s32 s0 = effect_motion_seq_update(&D_01B08468);
    s32 s1 = effect_script_run(&D_01B08408);

    if (particle_mgr_update(D_01B085F8, D_01B089D4) == 1 && s0 == 1 && s1 == 1) {
        SetTaskCountdown(s2, 3, effect_task_terminate_after_delay);
    }
}
