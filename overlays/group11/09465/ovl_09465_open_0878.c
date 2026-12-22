#include "rcef_overlay.h"

extern void rcefSetVibrate(int, int);

extern int D_01B01AF4;
extern void func_01B009A0(W3Task *);
extern void func_01B00ED8(W3Task *);
extern void func_01B01810(W3Task *);

void func_01B00878(W3Task *t)
{
    int caster;
    int i;

    caster = D_00313CB0.caster;
    for (i = 0; i < D_01B01AF4; i++) {
        W3Task *c = RcefStartTask(&D_00313CB0, func_01B01810);
        c->frame[c->sp].count = i;
    }
    rcefPlaySe(0);
    rcefSetVibrate(0, 0);
    rcefMainCreateTask(&D_00313CB0, func_01B00ED8);
    rcefTaskSetSeq(t, func_01B009A0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}
