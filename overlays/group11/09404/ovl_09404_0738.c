/* EE Battle-Effect Overlay: group 0x11, file 09404 (part 1: 0x01B00738..0x01B00D68, 15 functions) */
#include "rcef_overlay.h"

extern RcefObj *D_01B01370;
extern s32 D_01B01374;
extern s32 g_RcefMainCaster;

void rcefColorFade(unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, int frames);

void func_01B00788(W3Task *t);
void func_01B007D0(W3Task *t);
void func_01B00840(W3Task *t);
void func_01B00880(W3Task *t);
void func_01B008F0(W3Task *t);
void func_01B00938(W3Task *t);
void func_01B009F8(W3Task *t);
void func_01B00A40(W3Task *t);
void func_01B00AD0(W3Task *t);
void func_01B00B38(W3Task *t);
void func_01B00BA8(W3Task *t);
void func_01B00BE8(W3Task *t);
void func_01B00BF8(W3Task *t);
void func_01B00CB0(W3Task *t);
extern void func_01B00D68(W3Task *t);
extern void func_01B011B0(W3Task *t);

void func_01B00738(W3Task *t)
{
    D_01B01370 = 0;
    D_01B01374 = 60;
    rcefTaskSetSeq(t, func_01B00788);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00788(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00880);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B007D0(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 184);
    rcefTaskSetSeq(t, func_01B00840);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00840(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 185);
    rcefTaskSetSeq(t, func_01B00880);
}

void func_01B00880(W3Task *t)
{
    rcefColorSet(0, 0, 0, 0x40, 15);
    rcefPlaySe(0);
    rcefMainCreateTask(&D_00313CB0, func_01B00BF8);
    rcefTaskSetSeq(t, func_01B008F0);
    rcefTaskWait(t, 36);
}

void func_01B008F0(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 186);
    rcefTaskSetSeq(t, func_01B00938);
    rcefTaskWait(t, 24);
}

void func_01B00938(W3Task *t)
{
    int caster = D_00313CB0.caster;
    RcefObj *r;

    rcefColorFade(0xFF, 0xFF, 0xFF, 0x80, 0, 0, 0, 0x40, 8);
    rcefMainCreateTask(&D_00313CB0, func_01B00CB0);
    r = rcefMainCreateTask(&D_00313CB0, func_01B00D68);
    D_01B01370 = r;
    rcefTaskSetSeq(t, func_01B009F8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B009F8(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 187);
    rcefTaskSetSeq(t, func_01B00A40);
    rcefTaskWait(t, 30);
}

void func_01B00A40(W3Task *t)
{
    rcefColorFade(0xFF, 0xFF, 0xFF, 0x80, 0, 0, 0, 0x40, 12);
    rcefPlaySe(1);
    rcefSetDamage(-5, 0);
    rcefMainCreateTask(&D_00313CB0, func_01B011B0);
    rcefTaskSetSeq(t, func_01B00AD0);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
}

void func_01B00AD0(W3Task *t)
{
    rcefColorFade(0, 0, 0, 0x40, 0, 0, 0, 0, 15);
    rcefTaskSetSeq(t, func_01B00B38);
    rcefTaskWait(t, 20);
}

void func_01B00B38(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(t, func_01B00BA8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00BA8(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00BE8);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00BE8(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00BF8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.caster, 6);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -20.0f;
    o->pos[3] = 0;
    o->rot[0] = -15.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.25f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 3);
    rcefTaskSetSeq(t, func_01B00BE8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00CB0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.caster, 6);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -13.0f;
    o->pos[3] = 0;
    o->rot[0] = -15.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.15f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00BE8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}
