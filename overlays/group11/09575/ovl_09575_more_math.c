/* Overlay 9575: particle and scene helpers. */
#include "ffx/types.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern float D_01B02D60[4];
extern float D_01B02D70[4];
#include "../../types/TtVec.h"

void func_01B015E8(float *m)
{
    sceVu0Normalize(m, m);
    sceVu0Normalize(m + 4, m + 4);
    sceVu0Normalize(m + 8, m + 8);
}
void func_01B01628(void *a, int b, float *m)
{
    Ch_ElemGetMatrix(a, b, m);
    func_01B015E8(m);
}
void func_01B01650(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void func_01B01668(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void func_01B01680(float *v)
{
    OVL_VEC3_RANDOM_UNIT_BODY(v);
}

void func_01B01760(float *m, float scale)
{
    sceVu0UnitMatrix(m);
    m[10] = scale;
    m[5] = scale;
    m[0] = scale;
}

void func_01B017A0(float *a, float *b)
{
    float tmp[4];

    sceVu0CopyVector(tmp, a);
    sceVu0CopyVector(a, b);
    sceVu0CopyVector(b, tmp);
}

#define SHARED_FN func_01B017F0
#define SHARED_S1 D_01B02D60
#include "shared/func_01B02F20_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B018E8
#define SHARED_S1 D_01B02D70
#include "shared/func_01B03018_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
