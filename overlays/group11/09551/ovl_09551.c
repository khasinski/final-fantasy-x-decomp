/* EE Battle-Effect Overlay: group 0x11, file 09551 (group_index 507)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00720
 *
 * Minimal effect scene.
 */
#include "rcef_overlay.h"

extern u8 D_01B004F0[8];
extern u8 D_01B004F8[8];
extern u8 D_01B00730[8];

void rcef_seq_ready0_wait_motion(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);

void rcef_seq_wait_cue_idle(W3Task *t)
{
    W3Task *task = t;

    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    W3Task *task = t;

    rcefEffectReady(0);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void rcef_seq_reset_caster_motion(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00730, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, (int *)D_01B004F0, (struct HeapMgr *)D_01B004F8);
    rcefMainCreateTask(&D_00313CB0, rcef_seq_wait_cue_idle);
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

int func_01B00700(void)
{
    return 0;
}

int func_01B00708(void)
{
    return 0;
}

int func_01B00710(void)
{
    return 0;
}

int func_01B00718(void)
{
    return 0;
}
