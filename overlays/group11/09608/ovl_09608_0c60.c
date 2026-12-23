#include "p8_motion.h"
#include "p8_types.h"


typedef struct {
    u8 pad00[0x2C];
    void *w2C;
} Ovl09608Mgr;

extern s32 D_01B00040[];
extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion D_01B04568[];
extern s32 D_01B045C8[];
extern Ovl09608Mgr D_01B045D8;
extern u8 *D_01B04AE4;

extern void effect_target_set_visible(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void party_withdraw_main_task(P8Task *a0)
{
    int i;
    int r0, r1, r2;

    for (i = 0; i < 3; i++) {
        if (D_01B045C8[i] > 0) {
            if (--D_01B045C8[i] <= 0) {
                effect_target_set_visible(D_01B00040[i], 0);
            }
        }
    }
    r0 = effect_motion_seq_update(&D_01B04568[0]);
    r1 = effect_motion_seq_update(&D_01B04568[1]);
    r2 = effect_motion_seq_update(&D_01B04568[2]);
    if (particle_mgr_update(&D_01B045D8, D_01B04AE4) == 1 && r0 == 1 && r1 == 1 && r2 == 1 &&
        D_01B045C8[0] <= 0 && D_01B045C8[1] <= 0 && D_01B045C8[2] <= 0) {
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}
