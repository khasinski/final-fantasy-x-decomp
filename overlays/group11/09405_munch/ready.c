#include "shared/script/rcef/rcef_overlay.h"
void munch_approach_target_seq(W3Task *);
void munch_ready_seq(W3Task *task)
{
 rcefEffectReady(0);
 rcefTaskSetSeq(task,munch_approach_target_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMotionLevelSeq);
}
