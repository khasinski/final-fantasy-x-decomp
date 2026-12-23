/* EE Battle-Effect Overlay: group 0x11, file 09383 (group_index 339) & file 09410 (group_index 366)
 * Load base: 0x01B00000, .text: 0x01B004E0..0x01B00868 (904 bytes, 17 functions)
 */
#include "rcef_overlay.h"

extern int D_01B004A0[];
extern u8 D_01B004A8[0x38];
extern u8 D_01B00870[];

void rcef_seq_ready_wait_motion(W3Task *t);
void rcef_seq_spawn_target_par_darken(W3Task *t);
void rcef_seq_apply_damage_wait_only(W3Task *t);
void rcef_seq_restore_color_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void rcef_par_target_opt3_mode40_scale01(W3Task *t);

void rcef_seq_wait_cue_idle(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_ready_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready_wait_motion(W3Task *t)
{
    rcefEffectReady(1);
    rcefTaskSetSeq(t, rcef_seq_spawn_target_par_darken);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void rcef_seq_spawn_target_par_darken(W3Task *t)
{
    rcefColorSet(0, 0, 0, 64, 15);
    rcefMainCreateTask(&D_00313CB0, rcef_par_target_opt3_mode40_scale01);
    rcefTaskSetSeq(t, rcef_seq_apply_damage_wait_only);
    rcefTaskWait(t, 30);
}

void rcef_seq_apply_damage_wait_only(W3Task *t)
{
    rcefSetDamage(D_00313E50, 0);
    rcefTaskSetSeq(t, rcef_seq_restore_color_wait);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_restore_color_wait(W3Task *t)
{
    rcefColorSwap();
    rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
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

void rcef_par_target_opt3_mode40_scale01(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 3);
    rcefObjSetMode(o, 0x40);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.1f;
    o->scale[3] = 0;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00870, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B004A0, (struct HeapMgr *)D_01B004A8);
    rcefMainCreateTask(&D_00313CB0, rcef_seq_wait_cue_idle);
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

int func_01B00848(void)
{
    return 0;
}

int func_01B00850(void)
{
    return 0;
}

int func_01B00858(void)
{
    return 0;
}

int func_01B00860(void)
{
    return 0;
}
