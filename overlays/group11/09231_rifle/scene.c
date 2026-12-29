/* Effect 09231 (Rifle): The whole scene, a chain of steps run by the rcef task system. The caster starts a motion and
 * fires 20 frames later; the flash at the caster, the hit particle on the first target and the damage come in the
 * same moment. Then it plays one more motion and returns to its normal one. */
/* EE Battle-Effect Overlay: group 0x11, file 09231
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B009D8 (1312 bytes, 18 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "shared/script/rcef/rcef_seq.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];

void rifle_seq_aim_motion_delay(W3Task *t);
void rifle_seq_fire_and_wait_motion(W3Task *t);
void rifle_seq_recoil_motion_wait(W3Task *t);
void rifle_muzzle_flash_par_task(W3Task *t);
void rifle_target_hit_par_task(W3Task *t);

void rcef_seq_stream2_wait_cue_idle(W3Task *t)
{
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, rifle_seq_aim_motion_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void rifle_seq_aim_motion_delay(W3Task *t)
{
    rcefSetMotion(g_RcefMainCtx.caster, 186);
    rcefTaskSetSeq(t, rifle_seq_fire_and_wait_motion);
    rcefTaskWait(t, 20);
}

void rifle_seq_fire_and_wait_motion(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, rifle_muzzle_flash_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, rifle_target_hit_par_task);
    rcefTaskSetSeq(t, rifle_seq_recoil_motion_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rifle_seq_recoil_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_reset_caster_wait_only(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_dispatch_finish);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_dispatch_finish(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcef_seq_dispatch_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= RCEF_TASK_END;
}

void rifle_muzzle_flash_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(2);
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 18);
    rcef_obj_set_pos(o, 0.0f, 2.5f, -6.0f);
    rcef_obj_set_rot(o, 0.0f, 180.0f, 0.0f);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.15f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void rifle_target_hit_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = g_RcefMainCtx.targets[0];

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, target, 6);
    rcefObjSetMode(o, RCEF_OBJ_CHR_YAW);
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefSetDamage(target, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ rcef_seq_stream2_wait_cue_idle
#include "shared/script/rcef/rcef_callbacks.inc.c"
