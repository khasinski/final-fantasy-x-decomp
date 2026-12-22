#include "rcef_overlay.h"
extern int g_RcefMainCaster;
void func_0019FDF0(void *);
void func_01B00580(W3Task *t);
void func_01B007C0(W3Task *t);
void func_01B00808(W3Task *t);
void func_01B00850(W3Task *t);
void func_01B00970(W3Task *t);
void func_01B009B8(W3Task *t);
void func_01B00A28(W3Task *t);
void func_01B00A68(W3Task *t);

void func_01B007C0(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00808);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00808(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 192);
    rcefTaskSetSeq(t, func_01B00850);
    rcefTaskWait(t, 19);
}
