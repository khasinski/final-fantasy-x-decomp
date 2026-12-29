#include "shared/script/rcef/rcef_overlay.h"
extern int g_RcefMainCaster;
extern int g_cast_done;
void aqua_breath_init_bone4a_seq(W3Task *task);
void aqua_breath_ready_seq(W3Task *task);
void aqua_breath_windup_m178_30f_seq(W3Task *task);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *task);
void aqua_breath_sustain_m179_60f_seq(W3Task *task);
void aqua_breath_recover_m180_seq(W3Task *task);
void aqua_breath_finish_seq(W3Task *task);
void aqua_breath_task_end_seq(W3Task *task);

void aqua_breath_sustain_m179_60f_seq(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 179);
    rcefTaskSetSeq(task, aqua_breath_recover_m180_seq);
    rcefTaskWait(task, 60);
}

void aqua_breath_recover_m180_seq(W3Task *task)
{
    int caster = g_RcefMainCaster;
    rcefSetMotion(caster, 180);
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
