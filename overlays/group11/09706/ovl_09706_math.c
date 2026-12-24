/* EE battle-effect overlay 09706: byte-exact C.
 * .text 0x01B00DD8..0x01B011F4.
 * Compiled with ee-gcc 2.96 and the period delay-slot assembler.
 */
#include "ffx/types.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern float g_look_dir_up[4];
extern float g_look_at_up[4];
#include "../../types/TtVec.h"

void mtx_normalize_3x3(float *m)
{
    sceVu0Normalize(m, m);
    sceVu0Normalize(m + 4, m + 4);
    sceVu0Normalize(m + 8, m + 8);
}
void chr_get_elem_mtx_normalized(void *a, int b, float *m)
{
    Ch_ElemGetMatrix(a, b, m);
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
#include "shared/func_01B02F20_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 g_look_at_up
#include "shared/func_01B03018_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
