#include "rcef_overlay.h"
void func_01B00830(W3Task *);
void func_01B007E8(W3Task *t)
{
 rcefEffectReady(0);
 rcefTaskSetSeq(t,func_01B00830);
 rcefTaskCallSeq(t,rcefTaskWaitMotionLevelSeq);
}
