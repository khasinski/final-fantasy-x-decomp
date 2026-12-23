#include "common.h"

#include "ovl_resident.h"
extern struct Chr *D_01B006A8;

int func_01B01F68(void)
{
    Ch_SetCalcNorm(D_01B006A8, 0);
    Sg_PLightDispose();
    return 1;
}
