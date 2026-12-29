#include "shared/script/rcef/rcef_overlay.h"


extern int g_target_count;
extern void aqua_breath_sustain_seq(W3Task *);
extern void aqua_breath_sweep_seq(W3Task *);
extern void aqua_breath_target_hit_wait_seq(W3Task *);

void rcef_seq_spawn_target_waves_wait_motion(W3Task *task)
{
    int caster;
    int i;

    caster = g_RcefMainCtx.caster;
    for (i = 0; i < g_target_count; i++) {
        W3Task *c = RcefStartTask(&g_RcefMainCtx, aqua_breath_target_hit_wait_seq);
        c->frame[c->sp].count = i;
    }
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, aqua_breath_sweep_seq);
    rcefTaskSetSeq(task, aqua_breath_sustain_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}
