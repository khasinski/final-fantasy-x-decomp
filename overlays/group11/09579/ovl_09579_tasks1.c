#include "rcef_overlay.h"
extern int g_RcefMainCaster;
void func_0019FDF0(void *);
extern int D_01B01ABC;
void func_01B00580(W3Task *t);
void func_01B007C0(W3Task *t);
void func_01B00808(W3Task *t);
void func_01B00850(W3Task *t);
void func_01B00970(W3Task *t);
void func_01B009B8(W3Task *t);
void func_01B00A28(W3Task *t);
void func_01B00A68(W3Task *t);

void func_01B00970(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 193);
    rcefTaskSetSeq(t, func_01B009B8);
    rcefTaskWait(t, 90);
}

void func_01B009B8(W3Task *t)
{
    int caster = g_RcefMainCaster;
    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(t, func_01B00A28);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00A28(W3Task *t)
{
    D_01B01ABC = 1;
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00A68);
}

void func_01B00A68(W3Task *t)
{
    t->flags |= 4;
}
