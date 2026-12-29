/* Effect 09379 (Sleep): whole scene as steps of the resident RCEF task system. When textures and sounds are loaded
 * and the caster's motion is ready, the picture is tinted purple and one particle with a sound starts on the first
 * target. After 30 frames the result of the command is applied to that target; when the particle has ended, the tint
 * fades out. Also used by 09406, the version under water. */
/* EE Battle-Effect Overlay: group 0x11, file 09379 (group_index 335)
 * Load base: 0x01B00000, .text: 0x01B00558..0x01B008E0
 *
 *  */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "shared/script/rcef/rcef_seq.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_seq_spawn_target_par_tint_purple(W3Task *t);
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
    rcefMainCreateTask(&g_RcefMainCtx, rcef_par_target_opt3_scale01);
    rcefTaskSetSeq(task, rcef_seq_apply_damage_wait_only);
    rcefTaskWait(task, 30);
}

void rcef_seq_apply_damage_wait_only(W3Task *t)
{
    W3Task *task = t;

    rcefSetDamage(g_RcefMainFirstTarget, 0);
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
    t->flags |= RCEF_TASK_END;
}

void rcef_par_target_opt3_scale01(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 3);
    rcefObjSetMode(o, RCEF_OBJ_WORLD_AXES);
    rcef_obj_set_scale(o, 0.1f);
    rcefPlaySe(0);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ rcef_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
