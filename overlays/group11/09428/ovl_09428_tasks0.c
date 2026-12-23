#include "rcef_overlay.h"
extern int g_RcefMainCaster;
void aqua_breath_init_bone4a_seq(W3Task *t);
void aqua_breath_ready_seq(W3Task *t);
void aqua_breath_windup_m178_30f_seq(W3Task *t);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *t);
void aqua_breath_sustain_m179_60f_seq(W3Task *t);
void aqua_breath_recover_m180_seq(W3Task *t);
void aqua_breath_finish_seq(W3Task *t);
void aqua_breath_task_end_seq(W3Task *t);

void aqua_breath_ready_seq(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, aqua_breath_windup_m178_30f_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void aqua_breath_windup_m178_30f_seq(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 178);
    rcefTaskSetSeq(t, rcef_seq_spawn_target_waves_wait_motion);
    rcefTaskWait(t, 30);
}
