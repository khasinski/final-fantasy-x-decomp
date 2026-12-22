/* EE Battle-Effect Overlay: group 0x11, file 09422 (group_index 378)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00930 (1024 bytes, 18 functions)
 */
#include "rcef_overlay.h"

extern int D_01B004F0[];
extern u8 D_01B004F8[0x38];
extern u8 D_01B00940[];

void func_01B00568(W3Task *t);
void func_01B005B0(W3Task *t);
void func_01B00600(W3Task *t);
void func_01B00650(W3Task *t);
void func_01B006A8(W3Task *t);
void func_01B006D8(W3Task *t);
void func_01B006E8(W3Task *t);
void func_01B00778(W3Task *t);

void func_01B00530(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00568);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00568(W3Task *t)
{
    rcefEffectReady(1);
    rcefTaskSetSeq(t, func_01B005B0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B005B0(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B006E8);
    rcefTaskSetSeq(t, func_01B00600);
    rcefTaskWait(t, 15);
}

void func_01B00600(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B00778);
    rcefTaskSetSeq(t, func_01B00650);
    rcefTaskWait(t, 5);
}

void func_01B00650(W3Task *t)
{
    MsSetDamage(D_00313CB0.eff_id, D_00313CB0.targets[0], 0);
    rcefTaskSetSeq(t, func_01B006A8);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B006A8(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B006D8);
}

void func_01B006D8(W3Task *t)
{
    t->flags |= 4;
}

void func_01B006E8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 0);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.05f;
    o->scale[3] = 0;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B006D8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00778(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 0);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.1f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B006D8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00940, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B004F0, (struct HeapMgr *)D_01B004F8);
    rcefMainCreateTask(&D_00313CB0, func_01B00530);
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

int func_01B00910(void)
{
    return 0;
}

int func_01B00918(void)
{
    return 0;
}

int func_01B00920(void)
{
    return 0;
}

int func_01B00928(void)
{
    return 0;
}
