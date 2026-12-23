/* Battle-effect overlay 09419: byte-exact C helpers and callbacks. */
#include "common.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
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

void func_01B03490(void)
{
}

void func_01B03498(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}
