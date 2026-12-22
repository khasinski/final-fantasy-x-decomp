#include "scene.h"
#include "vu0.h"

extern void effect_target_make_scale_mtx(s32, float *);
extern void effect_target_make_scale_rot_mtx(s32, float *, float *);
extern void effect_target_set_transparent(s32, s32, float);
extern void effect_target_set_visible_appear(s32, s32);

void ovl_09438_01b01d98(P8Task *a0)
{
    SceneWork_09438 *work = D_01B09058;
    float *vel;
    float *pos;
    float *m;

    {
        float *p = &work->rot[0];
        float a = *p + 0.0314159282f;
        if (a > 3.14159274f) {
            a -= 6.28318548f;
        } else if (a < -3.14159274f) {
            a += 6.28318548f;
        }
        *p = a;
    }

    {
        float *p = &work->rot[1];
        float a = *p + 0.0628318563f;
        if (a > 3.14159274f) {
            a -= 6.28318548f;
        } else if (a < -3.14159274f) {
            a += 6.28318548f;
        }
        *p = a;
    }

    {
        float *acc = work->acc;
        vel = work->vel;
        __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(vel) : "memory");
        __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(acc) : "memory");
        __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2");
        __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(vel) : "memory");
    }

    pos = work->pos;
    VU0_ADD_XYZ_INPLACE(pos, vel);

    m = work->matrix;
    effect_target_make_scale_mtx(0, m);
    effect_target_make_scale_rot_mtx(0, m, work->rot);

    MMI_COPY_VEC_A3(&work->matrix[12], pos);

    work->flightFrames--;
    if (work->flightFrames == 10) {
        effect_target_set_transparent(0, 10, 0.0f);
    }
    if (work->flightFrames <= 0) {
        effect_target_set_visible_appear(0, 0);
        effect_task_free(a0);
    }
}
