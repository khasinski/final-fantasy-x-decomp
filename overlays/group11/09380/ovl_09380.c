/* EE Battle-Effect Overlay: group 0x11, file 09380 (group_index 336)
 * Load base: 0x01B00000, .text: 0x01B00468..0x01B007B0
 *
 * Small effect scene: falling mote on the first target.
 */
#include "rcef_overlay.h"

extern u8 D_01B00428[8];
extern u8 D_01B00430[8];
extern u8 D_01B007C0[8];

void func_01B004A0(W3Task *t);
void func_01B004E8(W3Task *t);
void func_01B00538(W3Task *t);
void func_01B00588(W3Task *t);
void func_01B005B8(W3Task *t);
void func_01B005C8(W3Task *t);

void func_01B00468(W3Task *t)
{
    W3Task *task = t;

    rcefTaskSetSeq(task, func_01B004A0);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void func_01B004A0(W3Task *t)
{
    W3Task *task = t;

    rcefEffectReady(1);
    rcefTaskSetSeq(task, func_01B004E8);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void func_01B004E8(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&D_00313CB0, func_01B005C8);
    rcefTaskSetSeq(task, func_01B00538);
    rcefTaskWait(task, 30);
}

void func_01B00538(W3Task *t)
{
    W3Task *task = t;

    rcefSetDamage(D_00313E50, 0);
    rcefTaskSetSeq(task, func_01B00588);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00588(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B005B8);
}

void func_01B005B8(W3Task *t)
{
    t->flags |= 4;
}

/* falling mote on the first target */
void func_01B005C8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 6);
    rcefObjSetMode(o, 64);
    o->pos[0] = 0;
    o->pos[1] = -2.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.06f;
    o->scale[1] = 0.06f;
    o->scale[2] = 0.06f;
    o->scale[3] = 0;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B005B8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B007C0, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, (int *)D_01B00428, (struct HeapMgr *)D_01B00430);
    rcefMainCreateTask(&D_00313CB0, func_01B00468);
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

int func_01B00790(void)
{
    return 0;
}

int func_01B00798(void)
{
    return 0;
}

int func_01B007A0(void)
{
    return 0;
}

int func_01B007A8(void)
{
    return 0;
}
