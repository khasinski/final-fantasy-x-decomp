#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
struct Chr;
extern struct Chr *D_01B006A8;
extern s32 D_01B00AB4;
extern float D_01B009E0[4];
extern u8 D_01B00758[];
extern void *D_01B00A4C;
extern u8 D_01B00A80[];

extern struct Chr *Ch_Allocate(s32);
extern void Ch_SetMotionType(struct Chr *, s32);
extern void Ch_SetFieldMode(struct Chr *, s32);
extern void Ch_SetGravMode(struct Chr *, s32);
extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);

s32 doom_chr_init(void)
{
    D_01B00AB4 = 0;
    if (D_01B006A8 == 0) {
        ChN_ReadSystemMGRP(0x3015, 1);
        D_01B006A8 = Ch_Allocate(0x3015);
        Ch_SetMotionType(D_01B006A8, 1);
        Ch_SetFieldMode(D_01B006A8, 1);
        Ch_SetGravMode(D_01B006A8, 0);
    }
    D_01B009F0[0] = D_01B00798;
    D_01B009F0[1] = D_01B00798;
    D_01B009F0[2] = D_01B00798;
    D_01B009F0[3] = 1.0f;
    D_01B009E0[0] = 0.0f;
    D_01B009E0[1] = 0.0f;
    D_01B009E0[2] = 0.0f;
    D_01B009E0[3] = 0.0f;
    effect_sys_motion_seq_init(D_01B00BC8, D_01B00758, D_01B006A8);
    Ch_OptposGet(D_01B00A4C, 0x10, D_01B00A80);
    return 1;
}
