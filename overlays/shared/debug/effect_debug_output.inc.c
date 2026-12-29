/* The length of a vector that is normalized on the way, and the debug output that retail compiles to nothing. They stand together in every
 * overlay with the ring of timed effects (gcc 2.9). */
#include "common.h"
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
