/* EE Battle-Effect Overlay: group 0x11, file 09379 (group_index 335)
 * Load base: 0x01B00000, .text: 0x01B00558..0x01B008E0
 *
 * Small effect scene: single target ring mote.
 */
#include "rcef_overlay.h"

extern u8 D_01B00518[8];
extern u8 D_01B00520[8];
extern u8 D_01B008F0[8];

void rcef_seq_ready_wait_motion(W3Task *t);
void rcef_seq_spawn_target_par_tint_purple(W3Task *t);
void rcef_seq_apply_damage_wait_only(W3Task *t);
void rcef_seq_restore_color_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void rcef_par_target_opt3_scale01(W3Task *t);

void rcef_seq_wait_cue_idle(W3Task *t)
{
    W3Task *task = t;

    rcefTaskSetSeq(task, rcef_seq_ready_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready_wait_motion(W3Task *t)
{
    W3Task *task = t;

    rcefEffectReady(1);
    rcefTaskSetSeq(task, rcef_seq_spawn_target_par_tint_purple);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void rcef_seq_spawn_target_par_tint_purple(W3Task *t)
{
    W3Task *task = t;

    rcefColorSet(48, 0, 48, 64, 15);
    rcefMainCreateTask(&D_00313CB0, rcef_par_target_opt3_scale01);
    rcefTaskSetSeq(task, rcef_seq_apply_damage_wait_only);
    rcefTaskWait(task, 30);
}

void rcef_seq_apply_damage_wait_only(W3Task *t)
{
    W3Task *task = t;

    rcefSetDamage(D_00313E50, 0);
    rcefTaskSetSeq(task, rcef_seq_restore_color_wait);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_restore_color_wait(W3Task *t)
{
    W3Task *task = t;

    rcefColorSwap();
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitColorSeq);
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

void rcef_par_target_opt3_scale01(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 3);
    rcefObjSetMode(o, 64);
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    o->scale[3] = 0;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B008F0, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, (int *)D_01B00518, (struct HeapMgr *)D_01B00520);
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

int func_01B008C0(void)
{
    return 0;
}

int func_01B008C8(void)
{
    return 0;
}

int func_01B008D0(void)
{
    return 0;
}

int func_01B008D8(void)
{
    return 0;
}
