#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "externs.h"
extern u8 *D_01B00CF4;
extern EffectScript D_01B0A550;
extern P8Motion D_01B0A5B0;
extern P8Motion D_01B0A5D0;

extern void blitz_ace_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);

void blitz_ace_script_task(void *a0)
{
    u8 *s0 = D_01B0A5F0;
    s32 s2;
    s32 s1;

    shape_draw_work_reset();
    D_01B00CF4 = D_01B0A5F8;
    s2 = effect_script_run(&D_01B0A550);
    if (Sg_GetPause() != 0) {
        return;
    }
    s1 = effect_motion_seq_update(&D_01B0A5B0);
    effect_motion_seq_update(&D_01B0A5D0);
    if (s2 == 0 || s1 == 0) {
        copy_vec(s0 + 0x1B80, s0 + 0x1BA0);
        copy_vec(s0 + 0x1BE0, s0 + 0x1C00);
        return;
    }
    *(s32 *)(s0 + 0x1F30) = 1;
    blitz_ace_cleanup();
    effect_task_free(a0);
}
