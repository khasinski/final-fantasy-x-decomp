/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern s32 g_RcefMainCaster;
void func_01B00F58(W3Task *t);
void func_01B00FC8(W3Task *t);
void func_01B01008(W3Task *t);
void func_01B00F58(W3Task *t)
{
    int caster=g_RcefMainCaster;
    rcefSetMotion(caster,0xb2);
    rcefTaskSetSeq(t,func_01B00FC8);
    rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
    t->frame[t->sp].count=caster;
}

void func_01B00FC8(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t,func_01B01008);
    rcefTaskCallSeq(t,rcefTaskWaitOnlyTaskSeq);
}

void func_01B01008(W3Task *t)
{
    t->flags |= 4;
}
