/* EE Battle-Effect Overlay: group 0x11, file 09403 (group_index 517)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00F28
 *
 * Effect scene: caster charge-up — motion 178..181 sequence, radial ring
 * sparks on the caster (optpos 27/43), a bind mote on the caster and an
 * 8-step finish counter.
 */
#include "rcef_overlay.h"

extern void rcefSetMove(int chr_id, int a1, int a2, int a3, int t0, int t1, float f12, float f13, float f14, float f15, float f16);
extern int D_01B004F0[];
extern u8 D_01B004F8[8];
extern u8 D_01B00F40[8];
extern int D_01B00F30; /* remaining ring steps */
extern int D_01B00F34; /* ring step total */

void rcefScreenShakeStart(int a0, int a1, int a2, int a3, float f12);
void rcefBlurStart(int a0, int a1, int a2);

void func_01B00580(W3Task *t);
void func_01B005C8(W3Task *t);
void func_01B00670(W3Task *t);
void func_01B006E8(W3Task *t);
void func_01B007B0(W3Task *t);
void func_01B00860(W3Task *t);
void func_01B00900(W3Task *t);
void func_01B00940(W3Task *t);
void func_01B00950(W3Task *t);
void func_01B009F0(W3Task *t);
void func_01B00A70(W3Task *t);
void func_01B00AD0(W3Task *t);
void func_01B00C10(W3Task *t);
void func_01B00D50(W3Task *t);

void func_01B00530(W3Task *t)
{
    D_01B00F30 = D_01B00F34 = 8;
    rcefTaskSetSeq(t, func_01B00580);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00580(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B005C8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B005C8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefPlaySe(0);
    rcefSetMove(caster, 2, 0, 32, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefSetMotion(caster, 178);
    rcefMainCreateTask(&D_00313CB0, func_01B00A70);
    rcefTaskSetSeq(t, func_01B00670);
    rcefTaskWait(t, 4);
}

/* charge-up setup: camera helpers, target cue, motion task */
void func_01B00670(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;
    W3Task *task = t;

    rcefMainCreateTask(&D_00313CB0, func_01B009F0);
    rcefTaskSetSeq(t, func_01B006E8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 179 + screen helpers */
void func_01B006E8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;
    W3Task *task = t;

    rcefSetMotion(caster, 179);
    rcefMainCreateTask(&D_00313CB0, func_01B00950);
    rcefScreenShakeStart(4, 30, 10, 4, 3.1415927f);
    rcefBlurStart(2, 64, 30);
    rcefSetDamage(-5, 0);
    rcefTaskSetSeq(task, func_01B007B0);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 180 + ring enable */
void func_01B007B0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMove(caster, 1, 0, 24, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefSetMotion(caster, 180);
    D_01B00F34 = 1;
    D_01B00F30 = 1;
    rcefTaskSetSeq(t, func_01B00860);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 181 + ring step 3 */
void func_01B00860(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 181);
    D_01B00F30 = D_01B00F34 = 3;
    rcefMainCreateTask(&D_00313CB0, func_01B00A70);
    rcefTaskSetSeq(t, func_01B00900);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void func_01B00900(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00940);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00940(W3Task *t)
{
    t->flags |= 4;
}

/* ring spark on the caster */
void func_01B00950(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, D_00313CB0.caster, 0);
    rcefObjSetMode(o, 64);
    o->scale[0] = 0.9f;
    o->scale[1] = 0.9f;
    o->scale[2] = 0.9f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00940);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* ring step tick: kick spark batches while steps remain */
void func_01B009F0(W3Task *t)
{
    if (D_01B00F30 <= 0) {
        rcefTaskSetSeq(t, func_01B00940);
        return;
    }
    rcefMainCreateTask(&D_00313CB0, func_01B00AD0);
    rcefMainCreateTask(&D_00313CB0, func_01B00C10);
    D_01B00F30 = D_01B00F30 - 1;
}

void func_01B00A70(W3Task *t)
{
    if (D_01B00F30 <= 0) {
        rcefTaskSetSeq(t, func_01B00940);
        return;
    }
    rcefMainCreateTask(&D_00313CB0, func_01B00D50);
    D_01B00F30 = D_01B00F30 - 1;
}

/* radial ring spark, optpos 27 */
void func_01B00AD0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float ang;
    float frac;

    frac = (float)(D_01B00F30 + 1) / (float)D_01B00F34;
    ang = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    rcefObjAttachChr(o, D_00313CB0.caster, 27);
    rcefObjSetMode(o, 64);
    o->flagsBC |= 0x4000;
    o->rot[2] = ang;
    o->rgba[0] = 0.8f;
    o->rgba[1] = 0.75f;
    o->rgba[2] = 0.7f;
    o->rgba[3] = frac;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
    rcefTaskSetSeq(t, func_01B00940);
    rcefTaskWait(t, 32);
}

/* radial ring spark, optpos 43 */
void func_01B00C10(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float ang;
    float frac;

    frac = (float)(D_01B00F30 + 1) / (float)D_01B00F34;
    ang = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    rcefObjAttachChr(o, D_00313CB0.caster, 43);
    rcefObjSetMode(o, 64);
    o->flagsBC |= 0x4000;
    o->rot[2] = ang;
    o->rgba[0] = 0.8f;
    o->rgba[1] = 0.75f;
    o->rgba[2] = 0.7f;
    o->rgba[3] = frac;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
    rcefTaskSetSeq(t, func_01B00940);
    rcefTaskWait(t, 32);
}

/* bind mote on the caster */
void func_01B00D50(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefObjAttachChrOpt(o, caster, 0);
    rcefObjSetMode(o, 64);
    o->pos[0] = 0;
    o->pos[1] = -1.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.5f;
    o->scale[1] = 0.5f;
    o->scale[2] = 0.5f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00940);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00F40, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B004F0, (struct HeapMgr *)D_01B004F8);
    rcefMainCreateTask(&D_00313CB0, func_01B00530);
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

int func_01B00F08(void)
{
    return 0;
}

int func_01B00F10(void)
{
    return 0;
}

int func_01B00F18(void)
{
    return 0;
}

int func_01B00F20(void)
{
    return 0;
}