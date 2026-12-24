/* Battle-effect overlay 09345: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
void rcefSetChrDirTarget2(int, int, int, int);
void all_attack_second_volley_motion_seq(W3Task *t);
void all_attack_second_volley_flash_seq(W3Task *t);
void all_attack_second_volley_fire_seq(W3Task *t);
void all_attack_spawn_muzzle_pair_seq(W3Task *t);
void all_attack_second_volley_motion_seq(W3Task *t)
{
    int caster=g_RcefMainCtx.caster;
    rcefSetChrDirTarget2(caster,g_RcefMainCtx.targets[g_RcefMainCtx.target_count-1],2,2);
    rcefSetMotion(caster,0xb1);
    rcefTaskSetSeq(t,all_attack_second_volley_flash_seq);
    rcefTaskWait(t,12);
}

void all_attack_second_volley_flash_seq(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx,all_attack_spawn_muzzle_pair_seq);
    rcefTaskSetSeq(t,all_attack_second_volley_fire_seq);
    rcefTaskWait(t,3);
}
