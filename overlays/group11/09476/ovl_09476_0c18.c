#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

#include "../../types/Ovl09476Work.h"

extern EffectScript D_01B087E8;
extern P8Motion D_01B08848;
extern Ovl09476Work *D_01B08868;

extern void func_01B00DC0(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int effect_script_run(EffectScript *);

void wakizashi_script_task(void *a0)
{
    Ovl09476Work *s1 = D_01B08868;
    int s0 = effect_script_run(&D_01B087E8);
    int v0 = effect_motion_seq_update(&D_01B08848);

    if (s0 != 0 && v0 != 0) {
        s1->w3388 = 1;
        func_01B00DC0();
        effect_task_free(a0);
    }
}
