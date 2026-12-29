#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void aqua_breath_sustain_m179_60f_seq(W3Task *);
void aqua_breath_target_splash_seq(W3Task *);
void aqua_breath_target_hit_wait_seq(W3Task *);
void aqua_breath_sweep_out_seq(W3Task *);
void aqua_breath_task_end_seq(W3Task *);
void aqua_breath_mouth_mist_fade_seq(W3Task *);

void aqua_breath_mouth_mist_bone73_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 73);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    rcef_obj_set_pos(obj, 3.5f, 0.5f, 0.0f);
    rcef_obj_set_rot(obj, 0.0f, -90.0f, 0.0f);
    rcef_obj_set_scale(obj, 0.2f);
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
