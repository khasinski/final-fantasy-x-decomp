#include "three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "externs.h"
extern P8PppMgr g_particle_mgr;
extern MeshEffect09206 *g_scene_work;

extern void shiva_summon_crystal_draw_task(P8Task *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

static inline float wrap_val(float a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

void shiva_summon_crystal_draw_start(void)
{
    float v0[4];
    float v1[4];
    MeshEffect09206 *s1 = g_scene_work;
    float *s3;
    float *s2;
    P8Task *t;

    particle_mgr_free(&g_particle_mgr, &s1->objects[3]);
    s3 = s1->poses[1].rotation.f;
    copy_vec(s1->mesh.modelRotation, s3);
    s2 = s1->poses[1].position.f;
    copy_vec(s1->mesh.modelPosition, s2);
    v0[0] = 0.0f;
    v0[1] = -16.0f;
    v0[2] = -2.0f;
    vec3_add_rotated_offset(s1->mesh.modelRotation, s1->mesh.modelPosition, v0);
    s1->mesh.rotation.vectors.overlay[0] = 0.0f;
    s1->mesh.rotation.vectors.overlay[2] = 0.0f;
    s1->mesh.rotation.vectors.reflection[0] = -0.75f;
    s1->mesh.rotation.vectors.reflection[1] = 1.0f;
    s1->mesh.rotation.vectors.overlay[1] = 0.62831855f;
    Sg_SetFocus(0, 0x50000);
    Sg_SetFocus(1, 0x50000);
    if (MsRnd() & 1) {
        copy_vec(v1, s3);
        v1[1] = wrap_val(v1[1] - 1.0995574f);
        effect_target_make_scale_rot_mtx(-1, s1->transforms[1].r, v1);
        effect_target_make_scale_rot_mtx(1, s1->transforms[2].r, v1);
        v1[1] = wrap_val(s1->poses[1].rotation.v.y - 1.5707964f);
        v0[0] = 0.0f;
        v0[1] = 0.6f;
        v0[2] = 1.5f;
        vec3_add_rotated_offset(v1, s2, v0);
        copy_vec(s1->poses[2].position.f, s2);
        s1->restorePose = 1;
    } else {
        s1->restorePose = 0;
    }
    t = effect_task_alloc(shiva_summon_crystal_draw_task);
    effect_task_enqueue(t);
    s1->meshTask = t;
}
