/* EE Battle-Effect Overlay: group 0x11, file 09240 (group_index 196) & file 09378 (group_index 334)
 * Load base: 0x01B00000, .text: 0x01B005D0..0x01B00968 (920 bytes, 17 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00590[];
extern u8 D_01B00598[0x38];
extern u8 D_01B00970[];

void func_01B00608(W3Task *t);
void func_01B00650(W3Task *t);
void func_01B006B8(W3Task *t);
void func_01B00708(W3Task *t);
void func_01B00748(W3Task *t);
void func_01B00788(W3Task *t);
void func_01B00798(W3Task *t);

void func_01B005D0(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00608);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00608(W3Task *t)
{
    rcefEffectReady(1);
    rcefTaskSetSeq(t, func_01B00650);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00650(W3Task *t)
{
    rcefColorSet(0, 0, 0, 64, 15);
    rcefMainCreateTask(&D_00313CB0, func_01B00798);
    rcefTaskSetSeq(t, func_01B006B8);
    rcefTaskWait(t, 30);
}

void func_01B006B8(W3Task *t)
{
    rcefSetDamage(D_00313E50, 0);
    rcefTaskSetSeq(t, func_01B00708);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00708(W3Task *t)
{
    rcefColorSwap();
    rcefTaskSetSeq(t, func_01B00748);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
}

void func_01B00748(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00788);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00788(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00798(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 3);
    rcefObjSetMode(o, 0x40);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.07f;
    o->scale[3] = 0;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00788);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00970, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00590, (struct HeapMgr *)D_01B00598);
    rcefMainCreateTask(&D_00313CB0, func_01B005D0);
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

int func_01B00948(void)
{
    return 0;
}

int func_01B00950(void)
{
    return 0;
}

int func_01B00958(void)
{
    return 0;
}

int func_01B00960(void)
{
    return 0;
}
