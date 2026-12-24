#include "triangle_scene.h"
#include "vector_ops.h"
#include "externs.h"

extern void effect_target_get_bone_pos(s32, s32, float *, void *);

void kozuka_throw_particles_start(void) {
    float vec[4];
    TriangleScene *work = g_scene;
    P8PObj *sub = &work->actors[1];
    float ang;

    particle_mgr_start(g_particle_mgr, sub, 1, 0, 0, 0, 0.01f);
    sub->rot.f[1] = work->yaw;
    vec[0] = -30.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;
    effect_target_get_bone_pos(-1, 0x73, vec, sub->trans.f);

    particle_mgr_start(g_particle_mgr, &work->actors[0], 0, 0, 0, 0, 0.05f);
    ang = work->yaw - 1.5707964f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    work->actors[0].rot.f[1] = ang;
    copy_vec(work->actors[0].trans.f, work->origin);
    work->actors[0].trans.f[1] -= 20.0f;
    work->actors[0].offset.f[0] = -20.0f;
}

void kozuka_embedded_knives_stop(void) {
    TriangleScene *work = g_scene;

    if (work->triangleTask != 0) {
        effect_task_free(work->triangleTask);
        work->triangleTask = 0;
    }
}
