/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern s32 g_RcefMainCaster;
void all_attack_recover_motion_seq(W3Task *t);
void all_attack_finish_seq(W3Task *t);
void all_attack_task_end_seq(W3Task *t);
void all_attack_recover_motion_seq(W3Task *t)
{
    int caster=g_RcefMainCaster;
    rcefSetMotion(caster,0xb2);
    rcefTaskSetSeq(t,all_attack_finish_seq);
    rcefTaskCallSeq(t,rcefTaskWaitMotionSeq);
    t->frame[t->sp].count=caster;
}

void all_attack_finish_seq(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t,all_attack_task_end_seq);
    rcefTaskCallSeq(t,rcefTaskWaitOnlyTaskSeq);
}

void all_attack_task_end_seq(W3Task *t)
{
    t->flags |= 4;
}
