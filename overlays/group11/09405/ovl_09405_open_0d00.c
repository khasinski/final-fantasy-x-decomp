/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B00D00..0x01B01AD8 (12 functions).
 */
#include "rcef_overlay.h"
#include "vu0.h"

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC4_SCALE(d, a, ki) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(ki) : "memory")

#define VEC4_SUB(d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")

#define VEC4_ADD(d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyzw $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")

extern float D_01B01C50[4][4];
extern float D_01B01C80[4];
extern float D_01B01C90[4];
extern float D_01B01CE0[4];
extern float D_01B01CF0[4];
extern float D_01B01D00[4];
extern int D_01B01D10;
extern int D_01B01D1C;

extern void func_01B00CF0(W3Task *t);
extern void func_01B01AD8(W3Task *t);

extern void func_0018F170(float *v);
extern void rcefObjClearMode(RcefObj *o);
extern void MsSetChrPos_thunk(int chr_id, float *pos);
extern void rcefScaleMatrix100(float *m);
extern void rcMat4fSetScale001(float *m);
extern void rcefVecToField(float *v);
extern int rcefGetChrElemNo(int chr_id, int a1);
extern float rcefGetChrDir(int chr_id);
extern float rcefAngleWrap(float a);
extern void MsSetChrVisible_thunk(int chr_id, int a1);
extern void rcefWeaponSetHide(int chr_id, int a1);
extern void rcefCreateChrClut(int chr_id);
extern void rcefCalcChrClutAddMul(int chr_id, float *a1, float *a2);
extern void rcefDisposeChrClut(int chr_id);
extern void rcefSetChrBaseMatrix(int chr_id, void *m, void *a2);
extern void rcefResetChrBaseMatrix(int chr_id);
extern void rcefCalcChrElemRotBaseMatrix(int chr_id, int a1, float *m, float *rot);
extern void rcefGetChrFrontVec(int chr_id, float *out);
extern void op_rt_m_yxz(void *out, void *m, float *rot, float *pos);

void func_01B00DC0(W3Task *t);
void func_01B01118(W3Task *t);
void func_01B012E8(W3Task *t);
void func_01B016C8(W3Task *t);
void func_01B018D0(W3Task *t);
void func_01B01930(W3Task *t);

void func_01B00D00(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 5.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = -90.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.08f;
    o->scale[1] = 0.08f;
    o->scale[2] = 0.08f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00DC0);
    rcefTaskWait(t, 6);
}

void func_01B00DC0(W3Task *t)
{
    rcefObjClearMode((RcefObj *)t);
    rcefTaskSetSeq(t, func_01B00CF0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00E00(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 2.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 90.0f;
    o->rot[2] = 10.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00CF0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00EC8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 2.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 2.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 90.0f;
    o->rot[2] = 10.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00CF0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00F90(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 2.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -2.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 90.0f;
    o->rot[2] = 10.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00CF0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B01060(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 281);
    o->pos[0] = 5.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = -90.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.15f;
    o->scale[1] = 0.15f;
    o->scale[2] = 0.15f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, func_01B00CF0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B01118(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 0);
    rcefObjSetMode(o, 32);
    o->pos[0] = 0.0f;
    o->pos[1] = -1.5f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.15f;
    o->scale[1] = 0.15f;
    o->scale[2] = 0.15f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 3);
    rcefTaskSetSeq(t, func_01B00CF0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B011C8(W3Task *t)
{
    float dir[4];
    int caster = D_00313CB0.caster;
    int target = D_00313CB0.targets[0];
    int ki;
    float s;

    D_01B01D10 = 0;
    rcefGetChrPos(target, 0, D_01B01CE0);
    rcefGetChrFrontVec(caster, dir);
    D_01B01CF0[0] = dir[0];
    D_01B01CF0[1] = -1.0f;
    D_01B01CF0[2] = dir[2];
    D_01B01CF0[3] = 0.0f;
    func_0018F170(D_01B01CF0);
    s = 1.5f;
    VEC3_SCALE(D_01B01CF0, D_01B01CF0, s);
    D_01B01D00[0] = -D_01B01CF0[0] / 6.0f;
    D_01B01D00[1] = -D_01B01CF0[1] / 6.0f;
    D_01B01D00[2] = -D_01B01CF0[2] / 6.0f;
    rcefTaskSetSeqCont(t, func_01B012E8);
}

void func_01B012E8(W3Task *t)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float rot[4];
    float c0[4];
    float c1[4];
    int caster = D_00313CB0.caster;
    Chr *chr = rcefGetChrHandle(caster);
    int target = D_00313CB0.targets[0];
    int idx = rcefGetChrElemNo(target, 6);
    int ki;

    if (D_01B01D10 < 10) {
        if (D_01B01D10 >= 5) {
            VEC3_ADD(D_01B01CF0, D_01B01CF0, D_01B01D00);
            VEC3_ADD(D_01B01CE0, D_01B01CE0, D_01B01CF0);
            rcMat4fSetScale001(m2);
            rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
            rot[1] = rcefGetChrDir(target);
            rot[0] = (float)D_01B01D10 * 0.05f;
            rcefVecToField(rot);
            op_rt_m_yxz(D_01B01C50, m2, rot, D_01B01CE0);
            ki = 0x3DCCCCCD;
            VEC3_SCALE(D_01B01C50[0], D_01B01C50[0], ki);
            VEC3_SCALE(D_01B01C50[1], D_01B01C50[1], ki);
            VEC3_SCALE(D_01B01C50[2], D_01B01C50[2], ki);
            rcefSetChrBaseMatrix(target, D_01B01C50, 0);
        }
    } else {
        if (D_01B01D10 == 10) {
            rcefSetMotion(target, 73);
            rcefWeaponSetHide(target, 0);
        }
        Ch_ElemGetMatrix(chr, 281, m0);
        rcefScaleMatrix100(m0);
        rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
        rot[1] = rcefAngleWrap(rcefGetChrDir(target) + 1.57079637f);
        rcefCalcChrElemRotBaseMatrix(target, idx, m1, rot);
        sceVu0MulMatrix(D_01B01C50, m0, m1);
        rcefSetChrBaseMatrix(target, D_01B01C50, D_01B01C90);
    }
    D_01B01D10++;
    if (t->frame[t->sp].count > 0) {
        c0[0] = 24.0f;
        c0[1] = 16.0f;
        c0[2] = 0.0f;
        c0[3] = 0.0f;
        c1[0] = 1.4f;
        c1[1] = 1.2f;
        c1[2] = 0.1f;
        c1[3] = 1.0f;
        if (D_01B01D1C == 0) {
            rcefCreateChrClut(target);
            rcefCalcChrClutAddMul(target, c0, c1);
        }
        MsSetChrVisible_thunk(target, 1);
        rcefWeaponSetHide(target, 1);
        rcefGetChrPos(target, 0, D_01B01CE0);
        rcefGetChrFrontVec(caster, D_01B01CF0);
        D_01B01D00[0] = 0.0f;
        D_01B01D00[1] = 1.0f;
        D_01B01D00[2] = 0.0f;
        D_01B01D00[3] = 0.0f;
        {
            float s = -2.0f;
            VEC3_SCALE(D_01B01CF0, D_01B01CF0, s);
        }
        D_01B01D00[2] = -D_01B01CF0[2] / 20.0f;
        D_01B01D10 = 0;
        D_01B01CF0[1] += 2.0f;
        D_01B01CF0[2] *= 2.5f;
        rcefSetMotion(target, 72);
        rcefTaskSetSeqCont(t, func_01B016C8);
    }
}

void func_01B016C8(W3Task *t)
{
    float m[16];
    float rot[4];
    int target = D_00313CB0.targets[0];
    int ki;

    VEC3_ADD(D_01B01CF0, D_01B01CF0, D_01B01D00);
    VEC3_ADD(D_01B01CE0, D_01B01CE0, D_01B01CF0);
    if (D_01B01CF0[1] >= 0.0f && D_01B01CE0[1] >= 0.0f) {
        VEC3_SCALE(D_01B01CF0, D_01B01CF0, 0.6f);
        VEC3_SCALE(D_01B01D00, D_01B01D00, 0.8f);
        D_01B01CE0[1] = 0.0f;
        D_01B01CF0[1] = -D_01B01CF0[1];
        if (D_01B01D10 == 0) {
            rcefSetDamage(target, 2);
        }
        rcefMainCreateTask(&D_00313CB0, func_01B01118);
        D_01B01D10++;
        if (D_01B01D10 >= 3) {
            D_01B01D10 = 0;
            rcefTaskSetSeq(t, func_01B018D0);
            rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
            t->frame[t->sp].count = target;
        }
    }
    rcMat4fSetScale001(m);
    rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
    rot[1] = rcefGetChrDir(target);
    rcefVecToField(rot);
    op_rt_m_yxz(D_01B01C50, m, rot, D_01B01CE0);
    ki = 0x3DCCCCCD;
    VEC3_SCALE(D_01B01C50[0], D_01B01C50[0], ki);
    VEC3_SCALE(D_01B01C50[1], D_01B01C50[1], ki);
    VEC3_SCALE(D_01B01C50[2], D_01B01C50[2], ki);
    rcefSetChrBaseMatrix(target, D_01B01C50, 0);
}

void func_01B018D0(W3Task *t)
{
    int target = D_00313E50;

    MsSetChrPos_thunk(target, D_01B01C80);
    rcefResetChrBaseMatrix(target);
    rcefSetMotion(target, 74);
    rcefTaskSetSeq(t, func_01B01930);
}

void func_01B01930(W3Task *t)
{
    float c0[4];
    float c1[4];
    float c2[4];
    float c3[4];
    int target = D_00313E50;

    if (D_01B01D1C == 0) {
        float f;
        int ki;
        c0[0] = 24.0f;
        c0[1] = 16.0f;
        c0[2] = 0.0f;
        c0[3] = 0.0f;
        c1[0] = 1.0f;
        c1[1] = 1.0f;
        c1[2] = 1.0f;
        c1[3] = 1.0f;
        c2[0] = 1.4f;
        c2[1] = 1.2f;
        c2[2] = 0.1f;
        c2[3] = 1.0f;
        f = (float)(10 - D_01B01D10) / 10.0f;
        VEC4_SCALE(c0, c0, f);
        VEC4_SUB(c3, c2, c1);
        VEC4_SCALE(c3, c3, f);
        VEC4_ADD(c3, c3, c1);
        rcefCalcChrClutAddMul(target, c0, c3);
    }
    D_01B01D10++;
    if (D_01B01D10 >= 11) {
        if (D_01B01D1C == 0) {
            rcefDisposeChrClut(target);
        }
        rcefTaskSetSeq(t, func_01B01AD8);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = target;
    }
}
