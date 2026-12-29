/* Effect 09381 (Confuse, Chaos, Shremedy): whole scene as steps of the resident RCEF task system. When textures and
 * sounds are loaded and the caster's motion is ready, the picture is darkened and one particle with a sound starts on
 * the first target. After 30 frames the result of the command is applied to that target; when the particle has ended,
 * the picture gets bright again. Also used by 09408, the version under water. */
/* EE Battle-Effect Overlay: group 0x11, file 09381 (group_index 337) & file 09408 (group_index 364)
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B00858 (928 bytes, 17 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "shared/script/rcef/rcef_seq.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rcef_par_target_opt6_scale008(W3Task *t);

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
    rcefMainCreateTask(&g_RcefMainCtx, rcef_par_target_opt6_scale008);
    rcefTaskSetSeq(t, rcef_seq_apply_damage_wait_only);
    rcefTaskWait(t, 30);
}

void rcef_seq_apply_damage_wait_only(W3Task *t)
{
    rcefSetDamage(g_RcefMainFirstTarget, 0);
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
    t->flags |= RCEF_TASK_END;
}

void rcef_par_target_opt6_scale008(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(0);
    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 6);
    rcefObjSetMode(o, RCEF_OBJ_WORLD_AXES);
    rcef_obj_set_pos(o, 0.0f, -2.0f, 0.0f);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.08f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ rcef_seq_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
