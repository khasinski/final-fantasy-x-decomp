#include "rcef_overlay.h"
void MsEffectEndMotion(int,int);
void func_01B01AD8(W3Task *t)
{
 MsEffectEndMotion(D_00313CB0.targets[0],0);
 t->flags |= 4;
}
