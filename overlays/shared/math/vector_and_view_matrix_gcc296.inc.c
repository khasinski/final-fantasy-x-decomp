/* Vector and matrix helpers of the overlays that were compiled with gcc 2.96 (09473, 09487, 09574, 09706, 09730; 09575 has the same
 * text of its own). The two look functions differ from vector_and_view_matrix.inc.c. */
#include "common.h"
#include "vector_normalization.h"
#include "shared/battle/resident_api.h"
#include "shared/task/timed/timed_effect_vector.h"

extern float g_look_dir_up[4];
extern float g_look_at_up[4];

void mtx_normalize_3x3(float *m)
{
    sceVu0Normalize(m, m);
    sceVu0Normalize(m + 4, m + 4);
    sceVu0Normalize(m + 8, m + 8);
}

void chr_get_elem_mtx_normalized(void *chr, int bone, float *m)
{
    Ch_ElemGetMatrix(chr, bone, m);
    mtx_normalize_3x3(m);
}

void mtx_copy_z_axis(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void mat4_copy_row2(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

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
#define SHARED_S1 g_look_dir_up
#include "matrix_look_direction_gcc296.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 g_look_at_up
#include "matrix_look_at_gcc296.inc.c"
#undef SHARED_FN
#undef SHARED_S1
