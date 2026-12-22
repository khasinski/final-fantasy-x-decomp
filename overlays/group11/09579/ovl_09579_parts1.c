#include "rcef_overlay.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void func_01B00970(W3Task *);
void func_01B01898(W3Task *);
void func_01B017E0(W3Task *);
void func_01B00EA8(W3Task *);
void func_01B00A68(W3Task *);
void func_01B00B20(W3Task *);

void func_01B00A78(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    rcefObjAttachChr(o, D_00313CB0.caster, 72);
    rcefObjSetMode(o, 0x100);
    o->rot[0] = 0.0f;
    o->rot[1] = -90.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, func_01B00B20);
    rcefTaskWait(t, 70);
}

void func_01B00B20(W3Task *t)
{
    ((RcefObj *)t)->rgba_vel[3] = -0.1f;
    rcefTaskSetSeq(t, func_01B00A68);
    rcefTaskWait(t, 10);
}
