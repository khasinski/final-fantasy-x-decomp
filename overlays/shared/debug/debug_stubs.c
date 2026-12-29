/* Overlay 9250: particle and scene helpers. */

#include "shared/task/timed/timed_effect.h"

#include "shared/math/vector_normalization.h"

#include "shared/battle/resident_api.h"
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

void func_01B01ED0(void)
{
}

void func_01B01ED8(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}
