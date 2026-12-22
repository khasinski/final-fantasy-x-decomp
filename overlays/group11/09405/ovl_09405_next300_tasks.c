#include "rcef_overlay.h"
extern int g_RcefMainCaster;
extern W3Task *D_01B01CD0;
void rcefTaskWaitMoveSeq(W3Task *);
void rcefSetMove(int, int, int, int, int, int, float, float, float, float, float);
void func_01B00848(W3Task *);
void func_01B00890(W3Task *);
void func_01B00900(W3Task *);
void func_01B00968(W3Task *);
void func_01B00A10(W3Task *);
void func_01B00AB8(W3Task *);
void func_01B00B00(W3Task *);
void func_01B00BA8(W3Task *);
void func_01B00BE8(W3Task *);
void func_01B00C80(W3Task *);
void func_01B00CB8(W3Task *);
void func_01B00CF0(W3Task *);
void func_01B011C8(W3Task *);
void func_01B00D00(W3Task *);
void func_01B00E00(W3Task *);
void func_01B00EC8(W3Task *);
void func_01B00F90(W3Task *);
void func_01B01060(W3Task *);

void func_01B00848(W3Task *t)
{
 rcefSetMotion(g_RcefMainCaster,176);
 rcefTaskSetSeq(t,func_01B00890);
 rcefTaskWait(t,25);
}
void func_01B00890(W3Task *t)
{
 D_01B01CD0=RcefStartTask(&D_00313CB0,func_01B011C8);
 rcefMainCreateTask(&D_00313CB0,func_01B00D00);
 rcefTaskSetSeq(t,func_01B00900);
 rcefTaskWait(t,20);
}
void func_01B00900(W3Task *t)
{
 int caster=g_RcefMainCaster;
 rcefPlaySeIfCueIdle(2);
 rcefTaskSetSeq(t,func_01B00968);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void func_01B00968(W3Task *t)
{
 int caster=D_00313CB0.caster;
 rcefSetMotion(caster,177);
 rcefMainCreateTask(&D_00313CB0,func_01B00E00);
 rcefMainCreateTask(&D_00313CB0,func_01B00EC8);
 rcefMainCreateTask(&D_00313CB0,func_01B00F90);
 rcefTaskSetSeq(t,func_01B00A10);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void func_01B00A10(W3Task *t)
{
 int caster=D_00313CB0.caster;
 rcefSetMotion(caster,177);
 rcefMainCreateTask(&D_00313CB0,func_01B00E00);
 rcefMainCreateTask(&D_00313CB0,func_01B00EC8);
 rcefMainCreateTask(&D_00313CB0,func_01B00F90);
 rcefTaskSetSeq(t,func_01B00AB8);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void func_01B00AB8(W3Task *t)
{
 rcefSetMotion(g_RcefMainCaster,178);
 rcefTaskSetSeq(t,func_01B00B00);
 rcefTaskWait(t,22);
}
void func_01B00B00(W3Task *t)
{
 int caster=D_00313CB0.caster;
 rcefPlaySe(1);
 D_01B01CD0->frame[D_01B01CD0->sp].count++;
 rcefMainCreateTask(&D_00313CB0,func_01B01060);
 rcefTaskSetSeq(t,func_01B00BE8);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void func_01B00BA8(W3Task *t)
{
 rcefSetMotion(g_RcefMainCaster,16);
 rcefTaskSetSeq(t,func_01B00BE8);
}
void func_01B00BE8(W3Task *t)
{
 int caster=g_RcefMainCaster;
 rcefResetCasterMotion();
 rcefSetMove(caster, 1, 0, 30, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
 rcefTaskSetSeq(t,func_01B00C80);
 rcefTaskCallSeq(t,rcefTaskWaitMoveSeq);
 t->frame[t->sp].count=caster;
}
void func_01B00C80(W3Task *t)
{
 rcefTaskSetSeq(t,func_01B00CB8);
 rcefTaskCallSeq(t,rcefTaskWaitOnlyTaskSeq);
}
void func_01B00CB8(W3Task *t)
{
 rcefTaskSetSeq(t,func_01B00CF0);
 rcefTaskCallSeq(t,func_01B00CB8);
}
void func_01B00CF0(W3Task *t)
{
 t->flags|=4;
}
