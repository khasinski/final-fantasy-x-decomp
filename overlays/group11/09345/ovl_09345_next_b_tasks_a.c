/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern s32 g_RcefMainCaster;
void rcefSetChrDirTarget2(int, int, int, int);
void all_attack_ready_seq(W3Task *t);
void all_attack_prep_motion_seq(W3Task *t);
void all_attack_face_first_target_seq(W3Task *t);
void all_attack_first_volley_delay_seq(W3Task *t);
void all_attack_first_volley_motion_seq(W3Task *t);
void all_attack_first_volley_fire_seq(W3Task *t);
void all_attack_spawn_muzzle_pair_seq(W3Task *t);
void all_attack_ready_seq(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t,all_attack_face_first_target_seq);
    rcefTaskCallSeq(t,rcefTaskWaitMotionLevelSeq);
}

void all_attack_prep_motion_seq(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster,0x79);
    rcefTaskSetSeq(t,all_attack_face_first_target_seq);
    rcefTaskWait(t,30);
}

void all_attack_face_first_target_seq(W3Task *t)
{
    rcefSetChrDirTarget2(D_00313CB0.caster,D_00313CB0.targets[0],2,2);
    rcefTaskSetSeq(t,all_attack_first_volley_motion_seq);
    rcefTaskWait(t,6);
}

void all_attack_first_volley_delay_seq(W3Task *t)
{
    rcefTaskSetSeq(t,all_attack_first_volley_motion_seq);
    rcefTaskWait(t,20);
}

void all_attack_first_volley_motion_seq(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster,0xb0);
    rcefMainCreateTask(&D_00313CB0,all_attack_spawn_muzzle_pair_seq);
    rcefTaskSetSeq(t,all_attack_first_volley_fire_seq);
    rcefTaskWait(t,3);
}
