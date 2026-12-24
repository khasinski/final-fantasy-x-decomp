/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
void all_attack_task_end_seq(W3Task *t);
void all_attack_damage_delay_seq(W3Task *t);
void all_attack_first_damage_seq(W3Task *t);
void all_attack_final_damage_seq(W3Task *t);
void all_attack_impact_se_wait_seq(W3Task *t)
{
    rcefPlaySe(1);
    rcefTaskSetSeq(t,all_attack_task_end_seq);
    rcefTaskCallSeq(t,rcefTaskWaitParEndSeq);
}

void all_attack_impact_blast_seq(W3Task *t)
{
    RcefObj *o=(RcefObj *)t;
    rcefObjSetMode(o,0x40);
    o->scale[2]=o->scale[1]=o->scale[0]=0.05f;
    o->scale[3]=0;
    rcefMainKickPar(&g_RcefMainCtx,o,0,2);
    rcefTaskSetSeq(t,all_attack_task_end_seq);
    rcefTaskCallSeq(t,rcefTaskWaitParEndSeq);
}

void all_attack_damage_delay_seq(W3Task *t)
{
    rcefTaskSetSeq(t,all_attack_first_damage_seq);
    rcefTaskWait(t,30);
}

void all_attack_first_damage_seq(W3Task *t)
{
    int i;
    for(i=0;i<g_RcefMainCtx.target_count;i++)rcefSetDamage(g_RcefMainCtx.targets[i],8);
    rcefTaskSetSeq(t,all_attack_final_damage_seq);
    rcefTaskWait(t,23);
}

void all_attack_final_damage_seq(W3Task *t)
{
    int i;
    for(i=0;i<g_RcefMainCtx.target_count;i++)rcefSetDamage(g_RcefMainCtx.targets[i],0);
    t->flags |= 4;
}
