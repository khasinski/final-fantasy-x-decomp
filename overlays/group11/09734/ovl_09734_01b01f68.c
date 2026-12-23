#include "common.h"

#include "ovl_resident.h"
extern struct Chr *D_01B006A8;

int effect_plight_dispose_done(void)
{
    Ch_SetCalcNorm(D_01B006A8, 0);
    Sg_PLightDispose();
    return 1;
}
