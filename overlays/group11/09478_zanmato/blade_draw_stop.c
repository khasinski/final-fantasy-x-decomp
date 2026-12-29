#include "vu0.h"
#include "shared/battle/attack/paired_scene.h"

extern Scene9478 *g_scene;

extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_task_free(void *);

void zanmato_blade_draw_stop(void)
{
    Scene9478 *work = g_scene;
    P8Task *task;

    MMI_COPY_VEC_A3(&work->scene.poses[1].rotation.q, &work->scene.poses[0].rotation.q);
    MMI_COPY_VEC_A3(&work->scene.poses[1].position.q, &work->scene.poses[0].position.q);
    effect_target_make_scale_rot_mtx(0, work->scene.transforms[1].r, &work->scene.poses[1].rotation);
    task = work->scene.poseTask;
    if (task != 0) {
        effect_task_free(task);
        work->scene.poseTask = 0;
    }
}
