/* Effect 09565 (Bingo!): a chain of steps run by the resident RCEF task system. The caster plays its motion; 70
 * frames later a particle starts at bone 35 of the caster, then the sound, and 54 frames after the sound a second
 * particle. When all tasks are over the caster's motion is ended. The overlay touches neither the targets nor the
 * damage. */
/* EE Battle-Effect Overlay: group 0x11, file 09565
 * Load base: 0x01B00000, .text: 0x01B00558..0x01B00A88 (1328 bytes, 21 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_seq_ready0_wait_motion(W3Task *task);
void bingo_seq_start_caster_motion(W3Task *task);
void bingo_seq_spawn_bone35_par(W3Task *task);
void bingo_seq_play_se0_delay(W3Task *task);
void bingo_seq_spawn_opt0_par_wait(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void bingo_caster_bone35_par_task(W3Task *task);
void bingo_caster_opt0_par_task(W3Task *task);
void bingo_caster_motion_186_wait(W3Task *task);
void bingo_caster_motion_187_finish(W3Task *task);

void rcef_seq_wait_cue_idle(W3Task *task)
{
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, bingo_seq_start_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void bingo_seq_start_caster_motion(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, bingo_caster_motion_186_wait);
    rcefTaskSetSeq(task, bingo_seq_spawn_bone35_par);
    rcefTaskWait(task, 70);
}

void bingo_seq_spawn_bone35_par(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, bingo_caster_bone35_par_task);
    rcefTaskSetSeq(task, bingo_seq_play_se0_delay);
    rcefTaskWait(task, 5);
}

void bingo_seq_play_se0_delay(W3Task *task)
{
    rcefPlaySe(0);
    rcefTaskSetSeq(task, bingo_seq_spawn_opt0_par_wait);
    rcefTaskWait(task, 54);
}

void bingo_seq_spawn_opt0_par_wait(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, bingo_caster_opt0_par_task);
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

void bingo_caster_bone35_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 35);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0.0f, -2.0f, 0.0f);
    rcef_obj_set_scale(obj, 0.13f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void bingo_caster_opt0_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_rot(obj, 0.0f, 180.0f, 0.0f);
    rcef_obj_set_scale(obj, 0.13f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void bingo_caster_motion_186_wait(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 186);
    rcefTaskSetSeq(task, bingo_caster_motion_187_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void bingo_caster_motion_187_finish(W3Task *task)
{
    rcefSetMotion(g_RcefMainCtx.caster, 187);
    task->flags |= RCEF_TASK_END;
}

#define RCEF_FIRST_SEQ rcef_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
