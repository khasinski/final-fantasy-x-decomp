#include "rcef_overlay.h"
extern int g_RcefMainCaster;
void func_0019FDF0(void *);
extern int D_01B01B20;
void func_01B00580(W3Task *t);
void func_01B007D0(W3Task *t);
void func_01B00818(W3Task *t);
void func_01B00860(W3Task *t);
void func_01B00980(W3Task *t);
void func_01B009C8(W3Task *t);
void func_01B00A38(W3Task *t);
void func_01B00A78(W3Task *t);

void func_01B00980(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 179);
    rcefTaskSetSeq(t, func_01B009C8);
    rcefTaskWait(t, 60);
}

void func_01B009C8(W3Task *t)
{
    int caster = g_RcefMainCaster;
    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(t, func_01B00A38);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00A38(W3Task *t)
{
    D_01B01B20 = 1;
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00A78);
}

void func_01B00A78(W3Task *t)
{
    t->flags |= 4;
}
