/* Effect 09422 (Break): it waits until the motion of the caster has ended or given its signal, then starts two
 * particle effects on the first target, the second one 15 frames after the first and twice as large. Then it deals
 * the damage and, when the particles are finished, resets the motion of the caster. The steps are task callbacks of
 * the resident rcef effect runtime. */
/* EE Battle-Effect Overlay: group 0x11, file 09422 (group_index 378)
 * Load base: 0x01B00000, .text: 0x01B00530..0x01B00930 (1024 bytes, 18 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_seq_ready_wait_motion(W3Task *task);
void break_seq_spawn_petrify_par1(W3Task *task);
void break_seq_spawn_petrify_par2(W3Task *task);
void rcef_seq_ms_damage_wait_only(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void rcef_par_target_opt0_scale005_se0(W3Task *task);
void rcef_par_target_opt0_par1_scale01(W3Task *task);

void rcef_seq_wait_cue_idle(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_ready_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready_wait_motion(W3Task *task)
{
    rcefEffectReady(1);
    rcefTaskSetSeq(task, break_seq_spawn_petrify_par1);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void break_seq_spawn_petrify_par1(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, rcef_par_target_opt0_scale005_se0);
    rcefTaskSetSeq(task, break_seq_spawn_petrify_par2);
    rcefTaskWait(task, 15);
}

void break_seq_spawn_petrify_par2(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, rcef_par_target_opt0_par1_scale01);
    rcefTaskSetSeq(task, rcef_seq_ms_damage_wait_only);
    rcefTaskWait(task, 5);
}

void rcef_seq_ms_damage_wait_only(W3Task *task)
{
    MsSetDamage(g_RcefMainCtx.eff_id, g_RcefMainCtx.targets[0], 0);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_reset_caster_motion(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void rcef_par_target_opt0_scale005_se0(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.targets[0], 0);
    rcef_obj_set_scale(obj, 0.05f);
    rcefPlaySe(0);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void rcef_par_target_opt0_par1_scale01(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.targets[0], 0);
    rcef_obj_set_scale(obj, 0.1f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ rcef_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
