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
extern void func_00110550(s32, s32);
extern void func_00110558(s32, s32);
extern void func_00110810(s32, s32);
extern void func_01B04480(void *, void *, s32);

s32 func_01B01C38(void)
{
    D_01B00BA4 = 0;
    if (D_01B00658 == 0) {
        func_00105050(0x3015, 1);
        D_01B00658 = (int)Ch_Allocate(0x3015);
        func_00110550(D_01B00658, 1);
        func_00110558(D_01B00658, 1);
        func_00110810(D_01B00658, 0);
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
        func_01B04480(D_01B00E68, D_01B007B0, D_01B00658);
    } else {
        func_01B04480(D_01B00E78, D_01B007F0, D_01B00658);
    }
    return 1;
}
