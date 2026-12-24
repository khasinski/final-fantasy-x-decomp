/* EE Battle-Effect Overlay: group 0x11, file 09404 (part 1: 0x01B00738..0x01B00D68, 15 functions) */
#include "rcef_overlay.h"
#include "rcef_pose.h"

extern RcefObj *g_shell_obj;
extern s32 g_smoke_trail_frames_left;
extern s32 g_RcefMainCaster;

void rcefColorFade(unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, int frames);

void rcef_seq_ready0_wait_motion(W3Task *task);
void mortar_seq_windup_motion_184_wait(W3Task *task);
void mortar_seq_aim_motion_185(W3Task *task);
void mortar_seq_darken_and_charge(W3Task *task);
void mortar_seq_fire_motion_delay24(W3Task *task);
void mortar_seq_launch_shell_wait_motion(W3Task *task);
void mortar_seq_recoil_motion_delay30(W3Task *task);
void mortar_seq_impact_flash_damage(W3Task *task);
void mortar_seq_restore_color_delay20(W3Task *task);
void mortar_seq_end_motion_188_wait(W3Task *task);
void rcef_seq_reset_caster_wait_only(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void mortar_charge_par_task(W3Task *task);
void mortar_muzzle_par_task(W3Task *task);
extern void mortar_shell_arc_par_task(W3Task *task);
extern void mortar_ground_blast_par_task(W3Task *task);

void mortar_seq_init_wait_cue(W3Task *task)
{
    g_shell_obj = 0;
    g_smoke_trail_frames_left = 60;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, mortar_seq_darken_and_charge);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void mortar_seq_windup_motion_184_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 184);
    rcefTaskSetSeq(task, mortar_seq_aim_motion_185);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void mortar_seq_aim_motion_185(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 185);
    rcefTaskSetSeq(task, mortar_seq_darken_and_charge);
}

void mortar_seq_darken_and_charge(W3Task *task)
{
    rcefColorSet(0, 0, 0, 0x40, 15);
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_charge_par_task);
    rcefTaskSetSeq(task, mortar_seq_fire_motion_delay24);
    rcefTaskWait(task, 36);
}

void mortar_seq_fire_motion_delay24(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 186);
    rcefTaskSetSeq(task, mortar_seq_launch_shell_wait_motion);
    rcefTaskWait(task, 24);
}

void mortar_seq_launch_shell_wait_motion(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;
    RcefObj *r;

    rcefColorFade(0xFF, 0xFF, 0xFF, 0x80, 0, 0, 0, 0x40, 8);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_muzzle_par_task);
    r = rcefMainCreateTask(&g_RcefMainCtx, mortar_shell_arc_par_task);
    g_shell_obj = r;
    rcefTaskSetSeq(task, mortar_seq_recoil_motion_delay30);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void mortar_seq_recoil_motion_delay30(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 187);
    rcefTaskSetSeq(task, mortar_seq_impact_flash_damage);
    rcefTaskWait(task, 30);
}

void mortar_seq_impact_flash_damage(W3Task *task)
{
    rcefColorFade(0xFF, 0xFF, 0xFF, 0x80, 0, 0, 0, 0x40, 12);
    rcefPlaySe(1);
    rcefSetDamage(-5, 0);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_ground_blast_par_task);
    rcefTaskSetSeq(task, mortar_seq_restore_color_delay20);
    rcefTaskCallSeq(task, rcefTaskWaitColorSeq);
}

void mortar_seq_restore_color_delay20(W3Task *task)
{
    rcefColorFade(0, 0, 0, 0x40, 0, 0, 0, 0, 15);
    rcefTaskSetSeq(task, mortar_seq_end_motion_188_wait);
    rcefTaskWait(task, 20);
}

void mortar_seq_end_motion_188_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_wait_only(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void mortar_charge_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 6);
    rcef_obj_set_pos(obj, 0.0f, 0.0f, -20.0f);
    rcef_obj_set_rot(obj, -15.0f, 0.0f, 0.0f);
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.25f;
    obj->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 3);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void mortar_muzzle_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 6);
    rcef_obj_set_pos(obj, 0.0f, 0.0f, -13.0f);
    rcef_obj_set_rot(obj, -15.0f, 0.0f, 0.0f);
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.15f;
    obj->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}
