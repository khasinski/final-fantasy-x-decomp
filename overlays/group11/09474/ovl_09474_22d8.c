#include "common.h"
#include "ovl_resident.h"

extern void *func_01B03630(s32, s32);

void func_01B022D8(float *a0)
{
    Ch_OptposGet(func_01B03630(0, 0), 0xE, a0);
}
