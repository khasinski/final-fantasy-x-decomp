#include "ovl_resident.h"
/* Shared 09142 (0x01B04158..0x01B042AC) & 09395 (0x01B05460..0x01B055B4). */
extern char D_01B047A8[];

void effect_debug_print_vec4_array(float (*v)[4], int n)
{
    int i;
    for (i = 0; i < n; i++, v++) {
        func_002EF240(D_01B047A8, (*v)[0], (*v)[1], (*v)[2], (*v)[3], i);
    }
}

#define SHARED_FN spline_init_linear_segment
#include "shared/func_01B04218_09142.inc.c"
#undef SHARED_FN
