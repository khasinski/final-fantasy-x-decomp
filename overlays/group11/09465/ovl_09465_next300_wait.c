#include "rcef_overlay.h"
void aqua_breath_windup_m192_25f_seq(W3Task *);
void aqua_breath_ready_seq(W3Task *t)
{
 rcefEffectReady(0);
 rcefTaskSetSeq(t,aqua_breath_windup_m192_25f_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMotionLevelSeq);
}
