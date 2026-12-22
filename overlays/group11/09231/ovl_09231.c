/* EE Battle-Effect Overlay: group 0x11, file 09231
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B009D8 (1312 bytes, 18 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00478[];
extern u8 D_01B00480[0x38];
extern u8 D_01B009E0[];

void func_01B00500(W3Task *t);
void func_01B00548(W3Task *t);
void func_01B00590(W3Task *t);
void func_01B00620(W3Task *t);
void func_01B00690(W3Task *t);
void func_01B006D0(W3Task *t);
void func_01B00708(W3Task *t);
void func_01B00718(W3Task *t);
void func_01B007F0(W3Task *t);

void func_01B004B8(W3Task *t)
{
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, func_01B00500);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00500(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00548);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00548(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster, 186);
    rcefTaskSetSeq(t, func_01B00590);
    rcefTaskWait(t, 20);
}

void func_01B00590(W3Task *t)
{
    int caster = D_00313CB0.caster;

    rcefMainCreateTask(&D_00313CB0, func_01B00718);
    rcefMainCreateTask(&D_00313CB0, func_01B007F0);
    rcefTaskSetSeq(t, func_01B00620);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00620(W3Task *t)
{
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(t, func_01B00690);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00690(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B006D0);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B006D0(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00708);
    rcefTaskCallSeq(t, func_01B006D0);
}

void func_01B00708(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00718(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(2);
    rcefObjAttachChr(o, D_00313CB0.caster, 18);
    o->pos[0] = 0.0f;
    o->pos[1] = 2.5f;
    o->pos[2] = -6.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 180.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.15f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00708);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B007F0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = D_00313CB0.targets[0];

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, target, 6);
    rcefObjSetMode(o, 0x10);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefSetDamage(target, 0);
    rcefTaskSetSeq(t, func_01B00708);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B009E0, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00478, (struct HeapMgr *)D_01B00480);
    rcefMainCreateTask(&D_00313CB0, func_01B004B8);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&D_00313CB0);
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

int func_01B009B8(void)
{
    return 0;
}

int func_01B009C0(void)
{
    return 0;
}

int func_01B009C8(void)
{
    return 0;
}

int func_01B009D0(void)
{
    return 0;
}
