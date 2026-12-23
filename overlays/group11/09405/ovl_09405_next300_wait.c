#include "rcef_overlay.h"
void munch_approach_target_seq(W3Task *);
void munch_ready_seq(W3Task *t)
{
 rcefEffectReady(0);
 rcefTaskSetSeq(t,munch_approach_target_seq);
 rcefTaskCallSeq(t,rcefTaskWaitMotionLevelSeq);
}
