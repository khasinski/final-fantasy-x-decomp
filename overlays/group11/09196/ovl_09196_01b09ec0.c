#include "common.h"
#include "externs.h"

extern s32 D_01B00BAC;
extern s32 D_01B00BB0[2];
extern u8 D_01B00BD0[];

void ChN_DataDispose(s32, s32);
void Ch_Dispose(s32);
void ChN_DisposeSystemMGRP(s32, s32);
struct Chr;
void Ch_SetOrgMatrix(struct Chr *, float *);
void Sg_AccSetClear(s32, s32, s32, s32);
void MsEffectEndMotion(s32, s32);
void MsEffectSetMotionFlag(s32);
void func_01B0BFF8(void *);

s32 anima_summon_cleanup(void)
{
    void *args[1];

    Sg_AccSetClear(0, 0, 0, 0);
    Ch_Dispose(D_01B00BAC);
    ChN_DataDispose(0x300F, 0);
    ChN_DisposeSystemMGRP(0x300F, 1);
    Ch_Dispose(D_01B00BB0[0]);
    Ch_Dispose(D_01B00BB0[1]);
    ChN_DataDispose(0x3010, 0);
    ChN_DisposeSystemMGRP(0x3010, 1);
    Ch_SetOrgMatrix(D_01B02410, 0);
    Ch_SetOrgMatrix(D_01B02650, 0);
    args[0] = D_01B00BD0;
    func_01B0BFF8(args);
    MsEffectSetMotionFlag(D_01B00740);
    MsEffectEndMotion(D_01B00740, 0);
    return 0;
}
