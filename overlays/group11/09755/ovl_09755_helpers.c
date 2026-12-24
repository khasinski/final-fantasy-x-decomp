/* EE battle-effect overlay 09755: byte-exact C.
 * .text 0x01B00D88..0x01B01504.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "timed_effect.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern float D_01B01850[4];
#include "../../types/TtVec.h"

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
#define SHARED_S1 D_01B01850
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN mtx_look_at
#define SHARED_S1 D_01B01850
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

void func_01B01258(void)
{
}

void func_01B01260(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

void func_01B01270(void)
{
}

void func_01B01278(void)
{
}

void func_01B01280(void)
{
}

void timed_effect_ring_init_quiet(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    memset(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end_quiet
#include "shared/func_01B034E0_09142.inc.c"
#undef SHARED_FN
