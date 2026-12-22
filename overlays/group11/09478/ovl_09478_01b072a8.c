#include "paired_scene.h"
#include "vu0.h"

extern Scene9478 *g_state_ptr;
extern void g_sym_6e90(P8Task *);

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void ovl_09478_01b072a8(void)
{
    Scene9478 *base = g_state_ptr;
    float *rotation;
    P8Task *p;

    base->scene.offsetY = 0;
    base->scene.offsetZ = 0;
    base->scene.angle = 0.15707963705062866f;
    base->scene.spinDelay = 15;
    base->scene.spinFrames = 48;

    rotation = base->scene.poses[1].rotation.f;
    MMI_COPY_VEC_A3(rotation, base->scene.poses[0].rotation.f);

    base->scene.poses[1].rotation.v.z = -1.5707963705062866f;
    base->scene.poses[1].position.v.y -= 15.0f;
    effect_target_make_scale_rot_mtx(0, base->scene.transforms[1].r, rotation);

    p = effect_task_alloc(g_sym_6e90);
    base->scene.poseTask = p;
    effect_task_enqueue(p);
}
