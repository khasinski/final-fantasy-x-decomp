#include "families/bushido/overdrive_blade_scene.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern void effect_target_make_scale_mtx(s32, float *);
extern void effect_target_make_scale_rot_mtx(s32, float *, float *);
extern void effect_target_set_transparent(s32, s32, float);
extern void effect_target_set_visible_appear(s32, s32);

void shooting_star_eject_flight_task(P8Task *task)
{
    SceneWork_09438 *work = g_scene_work;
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
        VU0_ADD_XYZ_SRC_FIRST(vel, vel, acc);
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
        effect_task_free(task);
    }
}
