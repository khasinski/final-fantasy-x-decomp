#include "common.h"

typedef struct {
    u8 *obj;
    float val;
} Arg0DA0_09621_be20;

void EgoCam_set_target_damp(Arg0DA0_09621_be20 *a)
{
    u8 *p = a->obj;
    p[0x139] = 0;
    *(float *)(p + 0x64) = a->val;
}
