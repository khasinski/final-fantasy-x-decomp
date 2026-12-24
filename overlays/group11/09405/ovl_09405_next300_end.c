#include "rcef_overlay.h"
void MsEffectEndMotion(int,int);
void munch_target_end_motion_seq(W3Task *t)
{
 MsEffectEndMotion(g_RcefMainCtx.targets[0],0);
 t->flags |= 4;
}
