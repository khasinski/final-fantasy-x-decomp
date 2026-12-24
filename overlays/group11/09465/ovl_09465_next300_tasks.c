#include "rcef_overlay.h"
#include "rcef_pose.h"
extern int g_RcefMainCaster;
extern int g_cast_done;
void aqua_breath_sustain_m193_90f_seq(W3Task *t);
void aqua_breath_recover_m194_seq(W3Task *t);
void aqua_breath_finish_seq(W3Task *t);
void aqua_breath_task_end_seq(W3Task *t);

void aqua_breath_sustain_m193_90f_seq(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 193);
    rcefTaskSetSeq(t, aqua_breath_recover_m194_seq);
    rcefTaskWait(t, 90);
}

void aqua_breath_recover_m194_seq(W3Task *t)
{
    int caster = g_RcefMainCaster;
    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(t, aqua_breath_finish_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void aqua_breath_finish_seq(W3Task *t)
{
    g_cast_done = 1;
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, aqua_breath_task_end_seq);
}

void aqua_breath_task_end_seq(W3Task *t)
{
    t->flags |= 4;
}

void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);
void aqua_breath_mouth_mist_fade_seq(W3Task *);
void aqua_breath_mouth_mist_bone11_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    rcefObjAttachChr(o, g_RcefMainCtx.caster, 11);
    rcefObjSetMode(o, 0x100);
    rcef_obj_set_rot(o, 0.0f, -90.0f, 0.0f);
    rcef_obj_set_scale(o, 0.1f);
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
