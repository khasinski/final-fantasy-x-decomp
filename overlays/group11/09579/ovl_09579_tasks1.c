#include "rcef_overlay.h"
extern int g_RcefMainCaster;
extern int g_cast_done;
void aqua_breath_init_bone48_seq(W3Task *t);
void aqua_breath_ready_seq(W3Task *t);
void aqua_breath_windup_m192_19f_seq(W3Task *t);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *t);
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
