#include "effect_camera.h"
#include "vu0.h"

#define COPY_VEC(dst, src) do { \
    MMI_COPY_VEC_A3(dst, src); \
} while (0)

void sceVu0InterVectorXYZ(float *dst, EffectVec *v1, EffectVec *v0, float t);

void effect_camera_track_step_lerp(EffectTrack *s, float *dst)
{
    s->pos += s->step;
    if (s->pos < 1.0f) {
        sceVu0InterVectorXYZ(dst, &s->to, &s->from, s->pos);
    } else {
        COPY_VEC(dst, &s->to);
        s->type = 0;
    }
}

void effect_camera_track_step_vel(EffectTrack *s, float *dst)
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
