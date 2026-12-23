#include "ovl_resident.h"
/* Twin functions 0x01B02A28..0x01B02B7C in 09575 (0x01B02A88..0x01B02BDC in 09574). */
extern char D_01B02E08[];

void effect_debug_print_vec4_array(float (*v)[4], int n)
{
    int i;
    for (i = 0; i < n; i++, v++) {
        func_002EF240(D_01B02E08, (*v)[0], (*v)[1], (*v)[2], (*v)[3], i);
    }
}

#define SHARED_FN spline_init_linear_segment
#include "shared/func_01B04218_09142.inc.c"
#undef SHARED_FN
