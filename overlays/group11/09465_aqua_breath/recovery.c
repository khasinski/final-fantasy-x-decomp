#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
extern int g_RcefMainCaster;
extern int g_cast_done;
void aqua_breath_sustain_m193_90f_seq(W3Task *task);
void aqua_breath_recover_m194_seq(W3Task *task);
void aqua_breath_finish_seq(W3Task *task);
void aqua_breath_task_end_seq(W3Task *task);

void aqua_breath_sustain_m193_90f_seq(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 193);
    rcefTaskSetSeq(task, aqua_breath_recover_m194_seq);
    rcefTaskWait(task, 90);
}

void aqua_breath_recover_m194_seq(W3Task *task)
{
    int caster = g_RcefMainCaster;
    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(task, aqua_breath_finish_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void aqua_breath_finish_seq(W3Task *task)
{
    g_cast_done = 1;
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, aqua_breath_task_end_seq);
}

void aqua_breath_task_end_seq(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void aqua_breath_mouth_mist_fade_seq(W3Task *);
void aqua_breath_mouth_mist_bone11_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 11);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    rcef_obj_set_rot(obj, 0.0f, -90.0f, 0.0f);
    rcef_obj_set_scale(obj, 0.1f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 2);
    rcefTaskSetSeq(task, aqua_breath_mouth_mist_fade_seq);
    rcefTaskWait(task, 70);
}
void aqua_breath_mouth_mist_fade_seq(W3Task *task)
{
    ((RcefObj *)task)->rgba_vel[3] = -0.1f;
    rcefTaskSetSeq(task, aqua_breath_task_end_seq);
    rcefTaskWait(task, 10);
}
