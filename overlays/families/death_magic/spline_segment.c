#include "shared/battle/resident_api.h"
/* Shared 09142 (0x01B04158..0x01B042AC) & 09395 (0x01B05460..0x01B055B4). */
extern char g_msg_vec4_entry[];

void effect_debug_print_vec4_array(float (*v)[4], int n)
{
    int i;
    for (i = 0; i < n; i++, v++) {
        printf(g_msg_vec4_entry, (*v)[0], (*v)[1], (*v)[2], (*v)[3], i);
    }
}

#define SHARED_FN spline_init_linear_segment
#include "shared/math/spline_linear_segment_init.inc.c"
#undef SHARED_FN
