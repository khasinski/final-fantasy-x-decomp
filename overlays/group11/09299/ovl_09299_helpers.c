/* Overlay 09299: matrix/vector helpers and timed callback queue. */
#include "timed_effect.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern float D_01B01B40[4];
extern char D_01B01B50[];
extern char D_01B01B60[];

#include "../../types/TtVec.h"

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
#define SHARED_S1 D_01B01B40
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 D_01B01B40
#include "shared/func_01B01EC0_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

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

void func_01B01760(void)
{
}

void func_01B01768(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

void func_01B01778(void)
{
}

void func_01B01780(void) {}
void func_01B01788(void) {}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 D_01B01B50
#define SHARED_S3 effect_debug_error
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end
#define SHARED_S1 effect_debug_log
#define SHARED_S2 D_01B01B60
#define SHARED_S3 effect_debug_error
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
