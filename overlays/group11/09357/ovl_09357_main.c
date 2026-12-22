/* EE Battle-Effect Overlay: group 0x11, file 09357
 * .text: 0x01B00768..0x01B01040 (18 functions, 2264B).
 */
#include "rcef_overlay.h"

extern float rcefLerp(int, float, float, float);
extern void func_01B00558(W3Task *t);

extern int D_01B00518[];
extern u8 D_01B00520[];
extern int D_01B01108;
extern int D_01B0110C;
extern int D_01B01110;
extern float D_01B01118[4];
extern float D_01B0111C;
extern float D_01B01124;
extern int D_01B01128;
extern int D_01B0112C;
extern u8 D_01B01130[];

void func_01B007B0(W3Task *t);
void func_01B00858(W3Task *t);
void func_01B00898(W3Task *t);
void func_01B008A8(RcefObj *o);
void func_01B00948(RcefObj *o);
void func_01B009C8(RcefObj *o);
void func_01B00A80(RcefObj *o);
void func_01B00B38(RcefObj *o);
void func_01B00BC8(RcefObj *o);
void func_01B00C30(RcefObj *o);
void func_01B00CE8(RcefObj *o);
void func_01B00DA0(W3Task *t);
void func_01B00DD8(W3Task *t);
void func_01B00E40(W3Task *t);
void func_01B00EA8(W3Task *t);
void func_01B00F10(RcefObj *o);

void func_01B00768(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B007B0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B007B0(W3Task *t)
{
    int caster = D_00313CB0.caster;
    rcefSetMotion(caster, 0xB2);
    rcefMainCreateTask(&D_00313CB0, func_01B008A8);
    rcefMainCreateTask(&D_00313CB0, func_01B00B38);
    rcefMainCreateTask(&D_00313CB0, func_01B00DA0);
    rcefTaskSetSeq(t, func_01B00858);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00858(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00898);
    rcefTaskCallSeq(t, rcefTaskWaitSoundCueSeq);
}

void func_01B00898(W3Task *t)
{
    t->flags |= 4;
}

void func_01B008A8(RcefObj *o)
{
    rcefObjAttachChr(o, D_00313CB0.caster, 69);
    rcefObjSetMode(o, 0x140);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -5.0f;
    o->pos[3] = 0;
    o->scale[0] = -0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = D_01B01124;
    o->scale[3] = 0.0f;
    rcefTaskSetSeq(&o->task, func_01B00948);
    rcefTaskWait(&o->task, 20);
}

void func_01B00948(RcefObj *o)
{
    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(1);
    *(float *)&o->rot[0] = 0.0f;
    o->rot[1] = D_01B0111C;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    D_01B01128 = 0;
    rcefTaskSetSeq(&o->task, func_01B009C8);
    rcefTaskWait(&o->task, 10);
}

void func_01B009C8(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[1], D_01B01118[2], (float)D_01B01128 / 60.0f);
    int c = *(int *)&D_01B01128 + 1;
    o->rot[1] = v;
    o->rot[0] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0.0f;
    D_01B01128 = c;
    if (c >= 60) {
        D_01B01128 = 0;
        rcefTaskSetSeq(&o->task, func_01B00A80);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void func_01B00A80(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[2], D_01B01118[1], (float)D_01B01128 / 60.0f);
    D_01B01128++;
    o->rot[0] = 0.0f;
    o->rot[1] = v;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    if (D_01B01128 >= 60) {
        rcefTaskSetSeq(&o->task, func_01B00898);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void func_01B00B38(RcefObj *o)
{
    rcefObjAttachChr(o, D_00313CB0.caster, 69);
    rcefObjSetMode(o, 0x140);
    o->pos[0] = 0.0f;
    o->pos[1] = 8.5f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = D_01B01124;
    o->scale[3] = 0.0f;
    rcefTaskSetSeq(&o->task, func_01B00BC8);
    rcefTaskWait(&o->task, 20);
}

void func_01B00BC8(RcefObj *o)
{
    *(float *)&o->rot[0] = 0.0f;
    o->rot[1] = D_01B0111C;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    D_01B0112C = 0;
    rcefTaskSetSeq(&o->task, func_01B00C30);
}

void func_01B00C30(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[1], D_01B01118[2], (float)D_01B0112C / 60.0f);
    int c = *(int *)&D_01B0112C + 1;
    o->rot[1] = v;
    o->rot[0] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0.0f;
    D_01B0112C = c;
    if (c >= 60) {
        D_01B0112C = 0;
        rcefTaskSetSeq(&o->task, func_01B00CE8);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void func_01B00CE8(RcefObj *o)
{
    float v = rcefLerp(1, D_01B01118[2], D_01B01118[1], (float)D_01B0112C / 60.0f);
    D_01B0112C++;
    o->rot[0] = 0.0f;
    o->rot[1] = v;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    if (D_01B0112C >= 60) {
        rcefTaskSetSeq(&o->task, func_01B00898);
        rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
    }
}

void func_01B00DA0(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00DD8);
    rcefTaskWait(t, 30);
}

void func_01B00DD8(W3Task *t)
{
    W3Task *child = RcefStartTask(&D_00313CB0, func_01B00F10);
    child->frame[child->sp].count = D_01B0110C;
    rcefTaskSetSeq(t, func_01B00E40);
    rcefTaskWait(t, 25);
}

void func_01B00E40(W3Task *t)
{
    W3Task *child = RcefStartTask(&D_00313CB0, func_01B00F10);
    child->frame[child->sp].count = D_01B01108;
    rcefTaskSetSeq(t, func_01B00EA8);
    rcefTaskWait(t, 20);
}

void func_01B00EA8(W3Task *t)
{
    W3Task *child = RcefStartTask(&D_00313CB0, func_01B00F10);
    child->frame[child->sp].count = D_01B01110;
    rcefTaskSetSeq(t, func_01B00898);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00F10(RcefObj *o)
{
    int idx = o->task.frame[o->task.sp].count;
    int tgt = D_00313CB0.targets[idx];
    rcefObjAttachChrOpt(o, tgt, 6);
    rcefObjSetMode(o, 0x10);
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefSetDamage(tgt, 0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(&o->task, func_01B00898);
    rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01130, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00518, (struct HeapMgr *)D_01B00520);
    rcefMainCreateTask(&D_00313CB0, func_01B00558);
    return 0;
}
