/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
void rcefSetChrDirTarget2(int, int, int, int);
void func_01B00D28(W3Task *t);
void func_01B00DA8(W3Task *t);
void func_01B00DF8(W3Task *t);
void func_01B01170(W3Task *t);
void func_01B00D28(W3Task *t)
{
    int caster=D_00313CB0.caster;
    rcefSetChrDirTarget2(caster,D_00313CB0.targets[D_00313CB0.target_count-1],2,2);
    rcefSetMotion(caster,0xb1);
    rcefTaskSetSeq(t,func_01B00DA8);
    rcefTaskWait(t,12);
}

void func_01B00DA8(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0,func_01B01170);
    rcefTaskSetSeq(t,func_01B00DF8);
    rcefTaskWait(t,3);
}
