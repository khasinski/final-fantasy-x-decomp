/* Overlay 9250: particle and scene helpers. */
#include "common.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
#include "../../types/TtVec.h"
extern float D_01B02BD0[4];

void func_01B01A08(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void func_01B01A10(float *v)
{
    OVL_VEC3_RANDOM_UNIT_BODY(v);
}

void func_01B01AE0(float *m, float scale)
{
    sceVu0UnitMatrix(m);
    m[10] = scale;
    m[5] = scale;
    m[0] = scale;
}

void func_01B01B20(float *a, float *b)
{
    float tmp[4];

    sceVu0CopyVector(tmp, a);
    sceVu0CopyVector(a, b);
    sceVu0CopyVector(b, tmp);
}

#define SHARED_FN func_01B01B70
#define SHARED_S1 D_01B02BD0
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B01C68
#define SHARED_S1 D_01B02BD0
#include "shared/func_01B01EC0_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
