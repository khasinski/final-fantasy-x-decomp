#include "p8_motion.h"
#include "p8_types.h"

extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion D_01B062E8;
extern int D_01B06D34;
extern u8 D_01B06D38[];
extern int D_01B06FE4;

void func_01B00DB8(void);
extern int effect_motion_seq_update(P8Motion *);
int particle_mgr_update(void *a0, int a1);

void func_01B00D28(P8Task *a0)
{
    int s0;
    int v1;

    func_01B00DB8();
    s0 = particle_mgr_update(D_01B06D38, D_01B06FE4);
    v1 = effect_motion_seq_update(&D_01B062E8);
    if (v1 == 1 && s0 == 1 && D_01B06D34 == 0) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
