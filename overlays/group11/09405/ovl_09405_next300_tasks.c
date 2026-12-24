#include "rcef_overlay.h"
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

void munch_swallow_motion_seq(W3Task *t)
{
 rcefSetMotion(g_RcefMainCaster,176);
 rcefTaskSetSeq(t,munch_swallow_start_seq);
 rcefTaskWait(t,25);
}
void munch_swallow_start_seq(W3Task *t)
{
 g_target_task=RcefStartTask(&g_RcefMainCtx,munch_target_swallow_init_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_suction_par_seq);
 rcefTaskSetSeq(t,munch_swallow_wait_seq);
 rcefTaskWait(t,20);
}
void munch_swallow_wait_seq(W3Task *t)
{
 int caster=g_RcefMainCaster;
 rcefPlaySeIfCueIdle(2);
 rcefTaskSetSeq(t,munch_first_chew_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void munch_first_chew_seq(W3Task *t)
{
 int caster=g_RcefMainCtx.caster;
 rcefSetMotion(caster,177);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_center_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_right_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_left_seq);
 rcefTaskSetSeq(t,munch_second_chew_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void munch_second_chew_seq(W3Task *t)
{
 int caster=g_RcefMainCtx.caster;
 rcefSetMotion(caster,177);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_center_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_right_seq);
 rcefMainCreateTask(&g_RcefMainCtx,munch_chew_splash_left_seq);
 rcefTaskSetSeq(t,munch_spit_motion_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void munch_spit_motion_seq(W3Task *t)
{
 rcefSetMotion(g_RcefMainCaster,178);
 rcefTaskSetSeq(t,munch_spit_release_seq);
 rcefTaskWait(t,22);
}
void munch_spit_release_seq(W3Task *t)
{
 int caster=g_RcefMainCtx.caster;
 rcefPlaySe(1);
 g_target_task->frame[g_target_task->sp].count++;
 rcefMainCreateTask(&g_RcefMainCtx,munch_spit_par_seq);
 rcefTaskSetSeq(t,munch_return_move_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
 t->frame[t->sp].count=caster;
}
void munch_return_motion_seq(W3Task *t)
{
 rcefSetMotion(g_RcefMainCaster,16);
 rcefTaskSetSeq(t,munch_return_move_seq);
}
void munch_return_move_seq(W3Task *t)
{
 int caster=g_RcefMainCaster;
 rcefResetCasterMotion();
 rcefSetMove(caster, 1, 0, 30, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
 rcefTaskSetSeq(t,munch_wait_children_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMoveSeq);
 t->frame[t->sp].count=caster;
}
void munch_wait_children_seq(W3Task *t)
{
 rcefTaskSetSeq(t,munch_task_dispatch_end);
 rcefTaskCallSeq(t,rcefTaskWaitOnlyTaskSeq);
}
void munch_task_dispatch_end(W3Task *t)
{
 rcefTaskSetSeq(t,munch_task_end_seq);
 rcefTaskCallSeq(t,munch_task_dispatch_end);
}
void munch_task_end_seq(W3Task *t)
{
 t->flags|=4;
}
