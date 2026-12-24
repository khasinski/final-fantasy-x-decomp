#include "three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "externs.h"
extern P8PppMgr g_particle_mgr;
extern MeshEffect09206 *g_scene_work;

extern void shiva_summon_crystal_draw_task(P8Task *);

static inline float wrap_val(float a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

/* Position Shiva's ice crystal mesh, optionally offset the alternate camera angle, and enqueue draw task. */
void shiva_summon_crystal_draw_start(void)
{
    float offset[4];
    float altRot[4];
    MeshEffect09206 *work = g_scene_work;
    float *baseRot;
    float *basePos;
    P8Task *task;

    particle_mgr_free(&g_particle_mgr, &work->objects[3]);
    baseRot = work->poses[1].rotation.f;
    copy_vec(work->mesh.modelRotation, baseRot);
    basePos = work->poses[1].position.f;
    copy_vec(work->mesh.modelPosition, basePos);
    offset[0] = 0.0f;
    offset[1] = -16.0f;
    offset[2] = -2.0f;
    vec3_add_rotated_offset(work->mesh.modelRotation, work->mesh.modelPosition, offset);
    work->mesh.rotation.vectors.overlay[0] = 0.0f;
    work->mesh.rotation.vectors.overlay[2] = 0.0f;
    work->mesh.rotation.vectors.reflection[0] = -0.75f;
    work->mesh.rotation.vectors.reflection[1] = 1.0f;
    work->mesh.rotation.vectors.overlay[1] = 0.62831855f;
    Sg_SetFocus(0, 0x50000);
    Sg_SetFocus(1, 0x50000);
    if (MsRnd() & 1) {
        copy_vec(altRot, baseRot);
        altRot[1] = wrap_val(altRot[1] - 1.0995574f);
        effect_target_make_scale_rot_mtx(-1, work->transforms[1].r, altRot);
        effect_target_make_scale_rot_mtx(1, work->transforms[2].r, altRot);
        altRot[1] = wrap_val(work->poses[1].rotation.v.y - 1.5707964f);
        offset[0] = 0.0f;
        offset[1] = 0.6f;
        offset[2] = 1.5f;
        vec3_add_rotated_offset(altRot, basePos, offset);
        copy_vec(work->poses[2].position.f, basePos);
        work->restorePose = 1;
    } else {
        work->restorePose = 0;
    }
    task = effect_task_alloc(shiva_summon_crystal_draw_task);
    effect_task_enqueue(task);
    work->meshTask = task;
}
