/* EE Battle-Effect Overlay: group 0x11, file 09381 (group_index 337) & file 09408 (group_index 364)
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B00858 (928 bytes, 17 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00478[];
extern u8 D_01B00480[0x38];
extern u8 D_01B00860[];

void func_01B004F0(W3Task *t);
void func_01B00538(W3Task *t);
void func_01B005A0(W3Task *t);
void func_01B005F0(W3Task *t);
void func_01B00630(W3Task *t);
void func_01B00660(W3Task *t);
void func_01B00670(W3Task *t);

void func_01B004B8(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B004F0);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B004F0(W3Task *t)
{
    rcefEffectReady(1);
    rcefTaskSetSeq(t, func_01B00538);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00538(W3Task *t)
{
    rcefColorSet(0, 0, 0, 64, 15);
    rcefMainCreateTask(&D_00313CB0, func_01B00670);
    rcefTaskSetSeq(t, func_01B005A0);
    rcefTaskWait(t, 30);
}

void func_01B005A0(W3Task *t)
{
    rcefSetDamage(D_00313E50, 0);
    rcefTaskSetSeq(t, func_01B005F0);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B005F0(W3Task *t)
{
    rcefColorSwap();
    rcefTaskSetSeq(t, func_01B00630);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
}

void func_01B00630(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00660);
}

void func_01B00660(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00670(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(0);
    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 6);
    rcefObjSetMode(o, 0x40);
    o->pos[0] = 0.0f;
    o->pos[1] = -2.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.08f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00660);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00860, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00478, (struct HeapMgr *)D_01B00480);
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

int func_01B00838(void)
{
    return 0;
}

int func_01B00840(void)
{
    return 0;
}

int func_01B00848(void)
{
    return 0;
}

int func_01B00850(void)
{
    return 0;
}
