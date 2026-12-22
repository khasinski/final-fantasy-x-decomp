#include "common.h"

#include "vector_ops.h"
#include "externs.h"
#include "vu0.h"

extern void vec3_add_rotated_offset(void *, void *, void *);

static inline void copy_vec_m(void *dst, void *src) {
    MMI_COPY_LQ_A3_SRC(src);
    __asm__ volatile("sq $7, %0" : "=m"(*(u_long128 *)dst) : : "memory");
}

void func_01B02640(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *s2 = D_01B0A5F0;
    u8 *s3 = s2 + 0x1C10;
    float a;
    u8 *s0;

    copy_vec_m(v0, s3);
    v1[0] = 0.0f;
    a = *(float *)(s2 + 0x1F10) + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    v1[1] = a;
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    v2[0] = 0.0f;
    v2[1] = -17.0f;
    v2[2] = 100.0f;
    v2[3] = 1.0f;
    vec3_add_rotated_offset(v1, v0, v2);
    copy_vec(s2 + 0x1C30, v0);
    copy_vec(s2 + 0x1C40, s3);
    v2[0] = 0.0f;
    v2[1] = -40.0f;
    v2[2] = -10.0f;
    v2[3] = 1.0f;
    vec3_add_rotated_offset(v1, s2 + 0x1C40, v2);
    s0 = s2 + 0x1BB0;
    *(s32 *)(s2 + 0x1F24) = 45;
    *(float *)(s2 + 0x1BF0) = 0.0f;
    *(float *)(s2 + 0x1BF4) = v1[1];
    *(float *)(s2 + 0x1BF8) = 0.0f;
    *(float *)(s2 + 0x1BFC) = 0.0f;
    effect_target_make_scale_rot_mtx(1, s0, s2 + 0x1BF0);
    copy_vec(s2 + 0x1BE0, v0);
    copy_vec(s2 + 0x1C00, v0);
    effect_target_set_org_mtx(1, s0);
}
