#include "rcef_overlay.h"
void func_01B00718(W3Task *);
void func_01B006D0(W3Task *t)
{
 func_001A2B58(0);
 rcefTaskSetSeq(t,func_01B00718);
 rcefTaskCallSeq(t,func_001A2098);
}
