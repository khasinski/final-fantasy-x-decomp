/* EE battle-effect overlay 09755: byte-exact C.
 * .text 0x01B00D88..0x01B01504.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "timed_effect.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern float g_look_at_up[4];
#include "../../types/TtVec.h"

void mtx_copy_z_axis(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void mat4_copy_row2(float *dst, float *src)
{
    sceVu0CopyVector(dst, src + 8);
}

void vec3_random_unit(float *out)
{
    OVL_VEC3_RANDOM_UNIT_BODY(out);
}

void mtx_make_scale_uniform(float *matrix, float scale)
{
    sceVu0UnitMatrix(matrix);
    matrix[10] = scale;
    matrix[5] = scale;
    matrix[0] = scale;
}

void vec4_swap(float *a, float *b)
{
    float saved[4];

    sceVu0CopyVector(saved, a);
    sceVu0CopyVector(a, b);
    sceVu0CopyVector(b, saved);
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

float vec3_normalize_len(float *vec)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(vec);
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

void timed_effect_ring_init_quiet(TtRing *ring, TtEnt *entries, int count)
{
    int i;

    memset(ring, 0, sizeof(*ring));
    ring->entries = entries;
    ring->count = count;
    ring->active = count;
    for (i = 0; i < count; i++) {
        ring->slot[i].enabled = 1;
    }
}

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end_quiet
#include "shared/func_01B034E0_09142.inc.c"
#undef SHARED_FN
