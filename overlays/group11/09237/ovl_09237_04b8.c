/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 1)
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B005A0 (3 functions)
 */
#include "rcef_overlay.h"

extern int D_01B01390;

void rcefPlayStream(int a0, int a1);

void func_01B00508(W3Task *t);
void func_01B00550(W3Task *t);
void func_01B005A0(W3Task *t);
void func_01B011A0(W3Task *t);

void func_01B004B8(W3Task *t)
{
    D_01B01390 = 0;
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, func_01B00508);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00508(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00550);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00550(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B011A0);
    rcefTaskSetSeq(t, func_01B005A0);
    rcefTaskWait(t, 0x1E);
}
