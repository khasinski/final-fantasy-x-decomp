/* EE Battle-Effect Overlay: group 0x11, file 09569 (group_index 542)
 * Load base: 0x01B00000, .text: 0x01B00580..0x01B00EB8
 *
 * Effect scene: caster/charge sequence — bind motes on the caster and target,
 * per-target motion cues (72..74, 176..180, 35/36) and a ring flash finish.
 */
#include "rcef_overlay.h"

extern void rcefSetMove(int chr_id, int a1, int a2, int a3, int t0, int t1, float f12, float f13, float f14, float f15, float f16);
extern void rcefResetMotion(int chr_id);
extern int MsGetDamageStatus(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
extern int D_01B00540[];
extern u8 D_01B00548[0x38];
extern u8 D_01B00ED0[8];
extern int D_01B00EC0; /* current bind target pointer */

void func_01B005F0(W3Task *t);
void func_01B00638(W3Task *t);
void func_01B006C8(W3Task *t);
void func_01B00708(W3Task *t);
void func_01B00740(W3Task *t);
void func_01B007E8(W3Task *t);
void func_01B00820(W3Task *t);
void func_01B00858(W3Task *t);
void func_01B00868(W3Task *t);
void func_01B00878(W3Task *t);
void func_01B00948(W3Task *t);
void func_01B009B8(W3Task *t);
void func_01B00A00(W3Task *t);
void func_01B00A70(W3Task *t);
void func_01B00AE0(W3Task *t);
void func_01B00B50(W3Task *t);
void func_01B00B80(W3Task *t);
void func_01B00BF0(W3Task *t);
void func_01B00C38(W3Task *t);
void func_01B00CC8(W3Task *t);
void func_01B00D50(W3Task *t);
int rcef_ovl_init(int eff_id);

void func_01B00580(W3Task *t)
{
    D_01B00EC0 = MsGetDamageStatus(D_00313CB0.eff_id, D_00313CB0.targets[0], 0, 0, 0, 0, 0, 0);
    rcefTaskSetSeq(t, func_01B005F0);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B005F0(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00638);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00638(W3Task *t)
{
    W3Task *task = t;

    rcefSetMove(D_00313CB0.caster, 11, 0, 84, 32, 32, 0.0f, 20.0f, 0.0f, 0.0f, 0.0f);
    rcefMainCreateTask(&D_00313CB0, func_01B00948);
    rcefTaskSetSeq(task, func_01B006C8);
    rcefTaskWait(task, 13);
}

void func_01B006C8(W3Task *t)
{
    rcefPlaySe(0);
    rcefTaskSetSeq(t, func_01B00708);
    rcefTaskWait(t, 70);
}

void func_01B00708(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00740);
    rcefTaskWait(t, 10);
}

/* caster motion 1 + bind check + charge kick */
void func_01B00740(W3Task *t)
{
    W3Task *task = t;

    rcefSetMove(D_00313CB0.caster, 1, 0, 104, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefMainCreateTask(&D_00313CB0, func_01B00878);
    if (D_01B00EC0 == 0) {
        rcefMainCreateTask(&D_00313CB0, func_01B00B80);
    }
    rcefTaskSetSeq(task, func_01B00820);
    rcefTaskWait(task, 13);
}

void func_01B007E8(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00820);
    rcefTaskWait(t, 13);
}

void func_01B00820(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00858);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00858(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00868);
}

void func_01B00868(W3Task *t)
{
    t->flags |= 4;
}

/* bind mote on the target */
void func_01B00878(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int chr = D_00313CB0.targets[0];

    if (D_01B00EC0 != 0) {
        rcefSetDamage(chr, 0);
    } else {
        rcefSetDamage(chr, 2);
    }
    rcefObjAttachChrOpt(o, chr, 0);
    rcefObjSetMode(o, 16);
    o->scale[0] = 0.05f;
    o->scale[1] = 0.05f;
    o->scale[2] = 0.05f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00868);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* caster motion 176 + frame save */
void func_01B00948(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 176);
    rcefTaskSetSeq(t, func_01B009B8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 177 */
void func_01B009B8(W3Task *t)
{
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 177);
    rcefTaskSetSeq(t, func_01B00A00);
    rcefTaskWait(t, 38);
}

/* caster motion 178 + frame save */
void func_01B00A00(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, func_01B00A70);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 179 + frame save */
void func_01B00A70(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 179);
    rcefTaskSetSeq(t, func_01B00AE0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 180 + frame save */
void func_01B00AE0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(t, func_01B00B50);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void func_01B00B50(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetCasterMotion();
    o->task.flags |= 4;
}

/* target motion 72 + frame save */
void func_01B00B80(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = D_00313CB0.targets[0];

    rcefSetMotion(target, 72);
    rcefTaskSetSeq(t, func_01B00BF0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = target;
}

/* target motion 73 */
void func_01B00BF0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = D_00313CB0.targets[0];

    rcefSetMotion(target, 73);
    rcefTaskSetSeq(t, func_01B00C38);
    rcefTaskWait(t, 15);
}

/* target motion 74 + branch on motion state */
void func_01B00C38(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = D_00313CB0.targets[0];
    rcefSetMotion(target, 74);
    if (MsGetChrStatWeak(target) < 2) {
        rcefTaskSetSeq(t, func_01B00CC8);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        o->task.frame[o->task.sp].count = target;
    } else {
        rcefTaskSetSeq(t, func_01B00D50);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        o->task.frame[o->task.sp].count = target;
    }
}

/* target motion 35/36 branch + frame save */
void func_01B00CC8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = D_00313CB0.targets[0];

    if (MsGetChrStatWeak(target) <= 0) {
        rcefSetMotion(target, 35);
    } else {
        rcefSetMotion(target, 36);
    }
    rcefTaskSetSeq(t, func_01B00D50);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = target;
}

/* end target motion + clear flag */
void func_01B00D50(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetMotion(D_00313CB0.targets[0]);
    o->task.flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00ED0, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00540, (struct HeapMgr *)D_01B00548);
    rcefMainCreateTask(&D_00313CB0, func_01B00580);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
    return 0;
}

int func_01B00E98(void)
{
    return 0;
}

int func_01B00EA0(void)
{
    return 0;
}

int func_01B00EA8(void)
{
    return 0;
}

int func_01B00EB0(void)
{
    return 0;
}