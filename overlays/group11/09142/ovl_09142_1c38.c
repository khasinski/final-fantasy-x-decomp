#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 D_01B00658;
extern const s32 D_01B00AB4;
extern s32 D_01B00BA4;
extern float D_01B00AD0[4];
extern float D_01B00AE0[4];
extern u8 D_01B007B0[];
extern u8 D_01B007F0[];

struct Chr;
extern void Ch_SetMotionType(s32, s32);
extern void Ch_SetFieldMode(s32, s32);
extern void Ch_SetGravMode(s32, s32);
extern void effect_sys_motion_seq_init(void *, void *, s32);

s32 death_chr_init(void)
{
    D_01B00BA4 = 0;
    if (D_01B00658 == 0) {
        ChN_ReadSystemMGRP(0x3015, 1);
        D_01B00658 = (int)Ch_Allocate(0x3015);
        Ch_SetMotionType(D_01B00658, 1);
        Ch_SetFieldMode(D_01B00658, 1);
        Ch_SetGravMode(D_01B00658, 0);
    }
    D_01B00AE0[0] = 1.0f;
    D_01B00AE0[1] = 1.0f;
    D_01B00AE0[2] = 1.0f;
    D_01B00AE0[3] = 1.0f;
    D_01B00AD0[0] = 0.0f;
    D_01B00AD0[1] = 0.0f;
    D_01B00AD0[2] = 0.0f;
    D_01B00AD0[3] = 0.0f;
    if (D_01B00AB4 != 0) {
        effect_sys_motion_seq_init(D_01B00E68, D_01B007B0, D_01B00658);
    } else {
        effect_sys_motion_seq_init(D_01B00E78, D_01B007F0, D_01B00658);
    }
    return 1;
}
