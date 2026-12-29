/* Effect 09569 (Megaton): attack on the first target, a chain of RCEF tasks. The caster moves to the target; then a
 * hit particle and the damage start on the target while the caster moves back to its battle position. If the damage
 * does not kill the target, it is also knocked down: it plays the motions 72 to 74 and gets up again as far as its HP
 * state allows. */
/* Overlay 09569, Megaton: the caster moves to the target, hits it and moves back. A target that survives plays motions of its own. */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"

extern void rcefSetMove(int chr_id, int mode, int target, int frames, int accelRatio, int brakeRatio, float initialSpeed, float targetOffset, float offset14C, float heightScale, float verticalAccel);
extern void rcefResetMotion(int chr_id);
extern int MsGetDamageStatus(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[8];
extern int g_target_will_die;

void rcef_seq_ready0_wait_motion(W3Task *task);
void megaton_seq_approach_start(W3Task *task);
void megaton_seq_play_se0_wait70(W3Task *task);
void megaton_seq_impact_delay10(W3Task *task);
void megaton_seq_impact_and_retreat(W3Task *task);
void megaton_seq_delay13_to_wait(W3Task *task);
void rcef_seq_wait_only_task(W3Task *task);
void rcef_seq_advance_finish(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void megaton_target_hit_par_task(W3Task *task);
void megaton_caster_motion_176_wait(W3Task *task);
void megaton_caster_motion_177_delay(W3Task *task);
void megaton_caster_motion_178_wait(W3Task *task);
void megaton_caster_motion_179_wait(W3Task *task);
void megaton_caster_motion_180_wait(W3Task *task);
void rcef_seq_reset_caster_and_finish(W3Task *task);
void megaton_target_motion_72_wait(W3Task *task);
void megaton_target_motion_73_delay(W3Task *task);
void megaton_target_motion_74_branch(W3Task *task);
void megaton_target_recovery_motion_wait(W3Task *task);
void rcef_seq_reset_target0_and_finish(W3Task *task);

void megaton_seq_init_status_wait_cue(W3Task *task)
{
    g_target_will_die = MsGetDamageStatus(g_RcefMainCtx.eff_id, g_RcefMainCtx.targets[0], 0, 0, 0, 0, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, megaton_seq_approach_start);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void megaton_seq_approach_start(W3Task *task)
{
    rcefSetMove(g_RcefMainCtx.caster, 11, 0, 84, 32, 32, 0.0f, 20.0f, 0.0f, 0.0f, 0.0f);
    rcefMainCreateTask(&g_RcefMainCtx, megaton_caster_motion_176_wait);
    rcefTaskSetSeq(task, megaton_seq_play_se0_wait70);
    rcefTaskWait(task, 13);
}

void megaton_seq_play_se0_wait70(W3Task *task)
{
    rcefPlaySe(0);
    rcefTaskSetSeq(task, megaton_seq_impact_delay10);
    rcefTaskWait(task, 70);
}

void megaton_seq_impact_delay10(W3Task *task)
{
    rcefTaskSetSeq(task, megaton_seq_impact_and_retreat);
    rcefTaskWait(task, 10);
}

void megaton_seq_impact_and_retreat(W3Task *task)
{
    rcefSetMove(g_RcefMainCtx.caster, 1, 0, 104, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefMainCreateTask(&g_RcefMainCtx, megaton_target_hit_par_task);
    if (g_target_will_die == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, megaton_target_motion_72_wait);
    }
    rcefTaskSetSeq(task, rcef_seq_wait_only_task);
    rcefTaskWait(task, 13);
}

void megaton_seq_delay13_to_wait(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_wait_only_task);
    rcefTaskWait(task, 13);
}

void rcef_seq_wait_only_task(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_advance_finish);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_advance_finish(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void megaton_target_hit_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int chr = g_RcefMainCtx.targets[0];

    if (g_target_will_die != 0) {
        rcefSetDamage(chr, 0);
    } else {
        rcefSetDamage(chr, 2);
    }
    rcefObjAttachChrOpt(obj, chr, 0);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_scale(obj, 0.05f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void megaton_caster_motion_176_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 176);
    rcefTaskSetSeq(task, megaton_caster_motion_177_delay);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void megaton_caster_motion_177_delay(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 177);
    rcefTaskSetSeq(task, megaton_caster_motion_178_wait);
    rcefTaskWait(task, 38);
}

void megaton_caster_motion_178_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(task, megaton_caster_motion_179_wait);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void megaton_caster_motion_179_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 179);
    rcefTaskSetSeq(task, megaton_caster_motion_180_wait);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void megaton_caster_motion_180_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_and_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_and_finish(W3Task *task)
{
    rcefResetCasterMotion();
    task->flags |= RCEF_TASK_END;
}

void megaton_target_motion_72_wait(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];

    rcefSetMotion(target, 72);
    rcefTaskSetSeq(task, megaton_target_motion_73_delay);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = target;
}

void megaton_target_motion_73_delay(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];

    rcefSetMotion(target, 73);
    rcefTaskSetSeq(task, megaton_target_motion_74_branch);
    rcefTaskWait(task, 15);
}

void megaton_target_motion_74_branch(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];
    rcefSetMotion(target, 74);
    if (MsGetChrStatWeak(target) < 2) {
        rcefTaskSetSeq(task, megaton_target_recovery_motion_wait);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = target;
    } else {
        rcefTaskSetSeq(task, rcef_seq_reset_target0_and_finish);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = target;
    }
}

void megaton_target_recovery_motion_wait(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];

    if (MsGetChrStatWeak(target) <= 0) {
        rcefSetMotion(target, 35);
    } else {
        rcefSetMotion(target, 36);
    }
    rcefTaskSetSeq(task, rcef_seq_reset_target0_and_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = target;
}

void rcef_seq_reset_target0_and_finish(W3Task *task)
{
    rcefResetMotion(g_RcefMainCtx.targets[0]);
    task->flags |= RCEF_TASK_END;
}

#define RCEF_FIRST_SEQ megaton_seq_init_status_wait_cue
#include "shared/script/rcef/rcef_callbacks.inc.c"
