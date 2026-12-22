/* EE Battle-Effect Overlay: group 0x11, file 09565
 * Load base: 0x01B00000, .text: 0x01B00558..0x01B00A88 (1328 bytes, 21 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00518[];
extern u8 D_01B00520[0x38];
extern u8 D_01B00A90[];

void func_01B00590(W3Task *t);
void func_01B005D8(W3Task *t);
void func_01B00628(W3Task *t);
void func_01B00678(W3Task *t);
void func_01B006B8(W3Task *t);
void func_01B00708(W3Task *t);
void func_01B00738(W3Task *t);
void func_01B00748(W3Task *t);
void func_01B007F8(W3Task *t);
void func_01B008A8(W3Task *t);
void func_01B00918(W3Task *t);

void func_01B00558(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00590);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00590(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B005D8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B005D8(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B008A8);
    rcefTaskSetSeq(t, func_01B00628);
    rcefTaskWait(t, 70);
}

void func_01B00628(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B00748);
    rcefTaskSetSeq(t, func_01B00678);
    rcefTaskWait(t, 5);
}

void func_01B00678(W3Task *t)
{
    rcefPlaySe(0);
    rcefTaskSetSeq(t, func_01B006B8);
    rcefTaskWait(t, 54);
}

void func_01B006B8(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B007F8);
    rcefTaskSetSeq(t, func_01B00708);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00708(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00738);
}

void func_01B00738(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00748(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 35);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0.0f;
    o->pos[1] = -2.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.13f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00738);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B007F8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.caster, 0);
    rcefObjSetMode(o, 0x10);
    o->rot[0] = 0.0f;
    o->rot[1] = 180.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.13f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00738);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B008A8(W3Task *t)
{
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 186);
    rcefTaskSetSeq(t, func_01B00918);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00918(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster, 187);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00A90, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00518, (struct HeapMgr *)D_01B00520);
    rcefMainCreateTask(&D_00313CB0, func_01B00558);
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

int func_01B00A68(void)
{
    return 0;
}

int func_01B00A70(void)
{
    return 0;
}

int func_01B00A78(void)
{
    return 0;
}

int func_01B00A80(void)
{
    return 0;
}
