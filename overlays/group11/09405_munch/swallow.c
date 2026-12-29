#include "shared/script/rcef/rcef_overlay.h"
extern int g_RcefMainCaster;
extern W3Task *g_target_task;
void rcefTaskWaitMoveSeq(W3Task *);
void rcefSetMove(int, int, int, int, int, int, float, float, float, float, float);
void munch_swallow_motion_seq(W3Task *);
void munch_swallow_start_seq(W3Task *);
void munch_swallow_wait_seq(W3Task *);
void munch_first_chew_seq(W3Task *);
void munch_second_chew_seq(W3Task *);
void munch_spit_motion_seq(W3Task *);
void munch_spit_release_seq(W3Task *);
void munch_return_motion_seq(W3Task *);
void munch_return_move_seq(W3Task *);
void munch_wait_children_seq(W3Task *);
void munch_task_dispatch_end(W3Task *);
void munch_task_end_seq(W3Task *);
void munch_target_swallow_init_seq(W3Task *);
void munch_suction_par_seq(W3Task *);
void munch_chew_splash_center_seq(W3Task *);
void munch_chew_splash_right_seq(W3Task *);
void munch_chew_splash_left_seq(W3Task *);
void munch_spit_par_seq(W3Task *);

void munch_swallow_motion_seq(W3Task *task)
{
 rcefSetMotion(g_RcefMainCaster,176);
 rcefTaskSetSeq(task,munch_swallow_start_seq);
 rcefTaskWait(task,25);
}
void munch_swallow_start_seq(W3Task *task)
{
 g_target_task=RcefStartTask(&g_RcefMainCtx,munch_target_swallow_init_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_suction_par_seq);
 rcefTaskSetSeq(task,munch_swallow_wait_seq);
 rcefTaskWait(task,20);
}
void munch_swallow_wait_seq(W3Task *task)
{
 int caster=g_RcefMainCaster;
 rcefPlaySeIfCueIdle(2);
 rcefTaskSetSeq(task,munch_first_chew_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMotionSeq);
 task->frame[task->sp].count=caster;
}
void munch_first_chew_seq(W3Task *task)
{
 int caster=g_RcefMainCtx.caster;
 rcefSetMotion(caster,177);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_center_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_right_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_left_seq);
 rcefTaskSetSeq(task,munch_second_chew_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMotionSeq);
 task->frame[task->sp].count=caster;
}
void munch_second_chew_seq(W3Task *task)
{
 int caster=g_RcefMainCtx.caster;
 rcefSetMotion(caster,177);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_center_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_right_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_left_seq);
 rcefTaskSetSeq(task,munch_spit_motion_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMotionSeq);
 task->frame[task->sp].count=caster;
}
void munch_spit_motion_seq(W3Task *task)
{
 rcefSetMotion(g_RcefMainCaster,178);
 rcefTaskSetSeq(task,munch_spit_release_seq);
 rcefTaskWait(task,22);
}
void munch_spit_release_seq(W3Task *task)
{
 int caster=g_RcefMainCtx.caster;
 rcefPlaySe(1);
 g_target_task->frame[g_target_task->sp].count++;
 rcefMainCreateTask(&g_RcefMainCtx,munch_spit_par_seq);
 rcefTaskSetSeq(task,munch_return_move_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMotionSeq);
 task->frame[task->sp].count=caster;
}
void munch_return_motion_seq(W3Task *task)
{
 rcefSetMotion(g_RcefMainCaster,16);
 rcefTaskSetSeq(task,munch_return_move_seq);
}
void munch_return_move_seq(W3Task *task)
{
 int caster=g_RcefMainCaster;
 rcefResetCasterMotion();
 rcefSetMove(caster, 1, 0, 30, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
 rcefTaskSetSeq(task,munch_wait_children_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMoveSeq);
 task->frame[task->sp].count=caster;
}
void munch_wait_children_seq(W3Task *task)
{
 rcefTaskSetSeq(task,munch_task_dispatch_end);
 rcefTaskCallSeq(task,rcefTaskWaitOnlyTaskSeq);
}
void munch_task_dispatch_end(W3Task *task)
{
 rcefTaskSetSeq(task,munch_task_end_seq);
 rcefTaskCallSeq(task,munch_task_dispatch_end);
}
void munch_task_end_seq(W3Task *task)
{
 task->flags|=4;
}
