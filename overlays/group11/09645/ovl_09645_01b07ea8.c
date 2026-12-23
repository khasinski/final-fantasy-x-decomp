#include "common.h"
#include "externs.h"

extern u8 D_01B00BC0[];

void ChN_DataDispose(s32, s32);
void Ch_Dispose(void *);
void ChN_DisposeSystemMGRP(s32, s32);
struct Chr;
void Ch_SetOrgMatrix(struct Chr *, float *);
void Sg_AccSetClear(s32, s32, s32, s32);
void MsEffectEndMotion(s32, s32);
void MsEffectSetMotionFlag(s32);
void func_01B08F38(void *);

s32 unused_anima_summon_cleanup(void)
{
    void *args[1];

    Sg_AccSetClear(0, 0, 0, 0);
    Ch_Dispose(D_01B00BAC);
    ChN_DataDispose(0x300F, 0);
    ChN_DisposeSystemMGRP(0x300F, 1);
    Ch_SetOrgMatrix(D_01B02400, 0);
    Ch_SetOrgMatrix(D_01B02640, 0);
    args[0] = D_01B00BC0;
    func_01B08F38(args);
    MsEffectSetMotionFlag(D_01B00740);
    MsEffectEndMotion(D_01B00740, 0);
    return 0;
}
