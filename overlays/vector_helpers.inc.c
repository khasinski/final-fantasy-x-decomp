/* Vector and matrix helpers and the debug output that retail compiles to nothing, in all overlays with gcc 2.9 that have them.
 * vector_debug_helpers.inc.c puts two more functions before and five behind; vector_helpers_gcc296.inc.c is the later build. */
#include "common.h"
#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
#include "types/TtVec.h"

extern float g_look_at_up[4];

void mtx_copy_z_axis(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

#ifdef VECTOR_HELPERS_COPY_ROW2 /* 09755 only */
void mat4_copy_row2(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}
#endif

void vec3_random_unit(float *v)
{
    OVL_VEC3_RANDOM_UNIT_BODY(v);
}

void mtx_make_scale_uniform(float *m, float scale)
{
    sceVu0UnitMatrix(m);
    m[10] = scale;
    m[5] = scale;
    m[0] = scale;
}

void vec4_swap(float *a, float *b)
{
    float tmp[4];

    sceVu0CopyVector(tmp, a);
    sceVu0CopyVector(a, b);
    sceVu0CopyVector(b, tmp);
}

#define SHARED_FN mtx_look_dir
#define SHARED_S1 g_look_at_up
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 g_look_at_up
#include "shared/func_01B01EC0_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#include "effect_debug_output.inc.c"
