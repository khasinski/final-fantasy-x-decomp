#include "rcef_overlay.h"
extern int g_RcefMainCaster;
void func_01B00580(W3Task *t);
void func_01B007D0(W3Task *t);
void func_01B00818(W3Task *t);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *t);
void func_01B00980(W3Task *t);
void func_01B009C8(W3Task *t);
void func_01B00A38(W3Task *t);
void func_01B00A78(W3Task *t);

void func_01B007D0(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00818);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00818(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 178);
    rcefTaskSetSeq(t, rcef_seq_spawn_target_waves_wait_motion);
    rcefTaskWait(t, 30);
}
