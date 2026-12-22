#include "common.h"

extern int D_01B00788;
extern int D_01B00978;
extern int Ch_SetCalcNorm(int, int);

void func_01B015A0(void)
{
    Ch_SetCalcNorm(D_01B00788, 0);
    D_01B00978 = 0;
}
