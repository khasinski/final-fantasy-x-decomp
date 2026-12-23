#include "common.h"
#include "ovl_resident.h"


void effect_sys_motion_seq_init(void **a0, void *a1, void *a2)
{
    memset(a0, 0, 16);
    a0[0] = a1;
    a0[1] = a2;
}
