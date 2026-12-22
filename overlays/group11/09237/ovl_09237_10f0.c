/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 3)
 * Load base: 0x01B00000, .text: 0x01B010F0..0x01B012C0 (4 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00478[];
extern u8 D_01B00480[0x38];
extern u8 D_01B01440[];
extern s32 g_RcefMainCaster;

void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);
void MsEffectEndMotion(int chr, int a1);

void func_01B004B8(W3Task *t);
void func_01B00B00(W3Task *t);
void func_01B01210(W3Task *t);

#define SHARED_FN func_01B010F0
#define SHARED_S1 func_01B00B00
#include "shared/func_01B010F0_09237.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void func_01B011A0(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0x7A);
    rcefTaskSetSeq(t, func_01B01210);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B01210(W3Task *t)
{
    MsEffectEndMotion(g_RcefMainCaster, 0);
    t->flags |= 4;
}

int func_01B01250(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01440, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00478, (struct HeapMgr *)D_01B00480);
    rcefMainCreateTask(&D_00313CB0, func_01B004B8);
    return 0;
}
