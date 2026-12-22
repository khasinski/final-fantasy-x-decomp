#include "rcef_overlay.h"
extern int g_RcefMainCaster;
void func_01B00878(W3Task *);
void func_01B00830(W3Task *t)
{
 func_001A2B80(g_RcefMainCaster,192);
 rcefTaskSetSeq(t,func_01B00878);
 rcefTaskWait(t,25);
}
