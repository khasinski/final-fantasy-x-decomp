#include "shared/script/rcef/rcef_overlay.h"
void aqua_breath_windup_m192_25f_seq(W3Task *);
void aqua_breath_ready_seq(W3Task *task)
{
 rcefEffectReady(0);
 rcefTaskSetSeq(task,aqua_breath_windup_m192_25f_seq);
 rcefTaskCallSeq(task,rcefTaskWaitMotionLevelSeq);
}
