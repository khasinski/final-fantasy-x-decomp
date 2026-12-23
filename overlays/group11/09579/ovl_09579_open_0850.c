#include "rcef_overlay.h"


extern int g_target_count;
extern void rcef_0970(W3Task *);
extern void rcef_0ea8(W3Task *);
extern void aqua_breath_target_hit_wait_seq(W3Task *);

void rcef_seq_spawn_target_waves_wait_motion(W3Task *t)
{
    int caster;
    int i;

    caster = D_00313CB0.caster;
    for (i = 0; i < g_target_count; i++) {
        W3Task *c = RcefStartTask(&D_00313CB0, aqua_breath_target_hit_wait_seq);
        c->frame[c->sp].count = i;
    }
    rcefPlaySe(0);
    rcefMainCreateTask(&D_00313CB0, rcef_0ea8);
    rcefTaskSetSeq(t, rcef_0970);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}
