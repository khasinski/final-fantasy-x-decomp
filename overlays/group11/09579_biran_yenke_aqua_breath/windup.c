#include "shared/script/rcef/rcef_overlay.h"
extern int g_RcefMainCaster;
void aqua_breath_init_bone48_seq(W3Task *task);
void aqua_breath_ready_seq(W3Task *task);
void aqua_breath_windup_m192_19f_seq(W3Task *task);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *task);
void aqua_breath_sustain_m193_90f_seq(W3Task *task);
void aqua_breath_recover_m194_seq(W3Task *task);
void aqua_breath_finish_seq(W3Task *task);
void aqua_breath_task_end_seq(W3Task *task);

void aqua_breath_ready_seq(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, aqua_breath_windup_m192_19f_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void aqua_breath_windup_m192_19f_seq(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 192);
    rcefTaskSetSeq(task, rcef_seq_spawn_target_waves_wait_motion);
    rcefTaskWait(task, 19);
}
