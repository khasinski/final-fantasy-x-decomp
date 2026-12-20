#include "p9_camera.h"
#include "vu0.h"

#define COPY_VEC(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

void func_002DD968(float *dst, P9Vec *v1, P9Vec *v0, float t);

void func_01B0A148(P9Track *s, float *dst)
{
    s->pos += s->step;
    if (s->pos < 1.0f) {
        func_002DD968(dst, &s->to, &s->from, s->pos);
    } else {
        COPY_VEC(dst, &s->to);
        s->type = 0;
    }
}

void func_01B0A198(P9Track *s, float *dst)
{
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(&s->from), "r"(&s->to) : "memory");
    __asm__ volatile("lqc2     $vf2, 0(%0)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%1)"
                     :
                     : "r"(&s->to), "r"(&s->from)
                     : "memory");

    VU0_ADD_XYZ_INPLACE(dst, &s->from);

    if (--s->total <= 0) {
        s->type = 0;
    }
}
