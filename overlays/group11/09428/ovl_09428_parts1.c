#include "rcef_overlay.h"
#include "rcef_pose.h"
void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void aqua_breath_sustain_m179_60f_seq(W3Task *);
void aqua_breath_target_splash_seq(W3Task *);
void aqua_breath_target_hit_wait_seq(W3Task *);
void aqua_breath_sweep_out_seq(W3Task *);
void aqua_breath_task_end_seq(W3Task *);
void aqua_breath_mouth_mist_fade_seq(W3Task *);

void aqua_breath_mouth_mist_bone73_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 73);
    rcefObjSetMode(o, 0x100);
    rcef_obj_set_pos(o, 3.5f, 0.5f, 0.0f);
    rcef_obj_set_rot(o, 0.0f, -90.0f, 0.0f);
    rcef_obj_set_scale(o, 0.2f);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, aqua_breath_mouth_mist_fade_seq);
    rcefTaskWait(t, 70);
}

void aqua_breath_mouth_mist_fade_seq(W3Task *t)
{
    ((RcefObj *)t)->rgba_vel[3] = -0.1f;
    rcefTaskSetSeq(t, aqua_breath_task_end_seq);
    rcefTaskWait(t, 10);
}
