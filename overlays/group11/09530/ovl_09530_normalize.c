#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
/* Scalar vector normalization in battle effect overlay 9530. */

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int effect_debug_log(char *fmt, ...)
{
    return 0;
}

void effect_debug_error(char *fmt, ...)
{
}

int effect_debug_screen_print(char *fmt, ...)
{
    return 0;
}

void func_01B01728(void)
{
}

void func_01B01730(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}
