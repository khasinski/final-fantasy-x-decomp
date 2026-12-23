#include "p8_motion.h"
#include "p8_types.h"
#include "externs.h"

extern void stone_breath_emit_cloud_step(void);
extern s32 particle_mgr_update(void *, void *);
extern int effect_motion_seq_update(P8Motion *);

extern P8Motion D_01B06328;
extern s32 D_01B06D3C;
extern void effect_task_terminate_after_delay(P8Task *);

void stone_breath_main_task(P8Task *s1)
{
    s32 s0;

    stone_breath_emit_cloud_step();
    s0 = particle_mgr_update(&D_01B06D78, D_01B07024);
    if (effect_motion_seq_update(&D_01B06328) == 1 && s0 == 1 && D_01B06D74 == 0 && D_01B06D3C <= 0) {
        s1->arg.value = 3;
        s1->top->fn = effect_task_terminate_after_delay;
    }
}
