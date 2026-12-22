#include "rcef_overlay.h"
extern int g_RcefMainCaster;
extern int D_01B01AEC;
void func_01B009A0(W3Task *t);
void func_01B009E8(W3Task *t);
void func_01B00A58(W3Task *t);
void func_01B00A98(W3Task *t);

void func_01B009A0(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 193);
    rcefTaskSetSeq(t, func_01B009E8);
    rcefTaskWait(t, 90);
}

void func_01B009E8(W3Task *t)
{
    int caster = g_RcefMainCaster;
    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(t, func_01B00A58);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00A58(W3Task *t)
{
    D_01B01AEC = 1;
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00A98);
}

void func_01B00A98(W3Task *t)
{
    t->flags |= 4;
}

void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void func_01B00B50(W3Task *);
void func_01B00AA8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    rcefObjAttachChr(o, D_00313CB0.caster, 11);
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
    rcefTaskSetSeq(t, func_01B00B50);
    rcefTaskWait(t, 70);
}
void func_01B00B50(W3Task *t)
{
    ((RcefObj *)t)->rgba_vel[3] = -0.1f;
    rcefTaskSetSeq(t, func_01B00A98);
    rcefTaskWait(t, 10);
}
