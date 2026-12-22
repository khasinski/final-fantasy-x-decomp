/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern s32 g_RcefMainCaster;
void rcefSetChrDirTarget2(int, int, int, int);
void func_01B00A20(W3Task *t);
void func_01B00A68(W3Task *t);
void func_01B00AB0(W3Task *t);
void func_01B00B08(W3Task *t);
void func_01B00B40(W3Task *t);
void func_01B00BA8(W3Task *t);
void func_01B01170(W3Task *t);
void func_01B00A20(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t,func_01B00AB0);
    rcefTaskCallSeq(t,rcefTaskWaitMotionLevelSeq);
}

void func_01B00A68(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster,0x79);
    rcefTaskSetSeq(t,func_01B00AB0);
    rcefTaskWait(t,30);
}

void func_01B00AB0(W3Task *t)
{
    rcefSetChrDirTarget2(D_00313CB0.caster,D_00313CB0.targets[0],2,2);
    rcefTaskSetSeq(t,func_01B00B40);
    rcefTaskWait(t,6);
}

void func_01B00B08(W3Task *t)
{
    rcefTaskSetSeq(t,func_01B00B40);
    rcefTaskWait(t,20);
}

void func_01B00B40(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster,0xb0);
    rcefMainCreateTask(&D_00313CB0,func_01B01170);
    rcefTaskSetSeq(t,func_01B00BA8);
    rcefTaskWait(t,3);
}
