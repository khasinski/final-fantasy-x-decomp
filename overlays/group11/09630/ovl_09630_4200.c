#include "three_pass_mesh_state.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern P8PppMgr g_particle_mgr;
extern MeshEffect09630 *g_scene_work;

extern void effect_gs_copy_fb_to_vram_d00(void);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern void sceVu0RotMatrix(void *, void *, float *);
extern void mesh_draw_three_pass(void *, void *, void *, s32, s32, s32);
extern void particle_mgr_free(void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void shiva_summon_crystal_draw_task(P8Task *task) {
    float m0[16];
    float m1[16];
    float m2[16];
    MeshEffect09630 *s2 = g_scene_work;
    float *p = &s2->mesh.rotation.vectors.reflection[1];
    float ang;
    s32 i;

    ang = *p + 0.015707964f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
    effect_gs_copy_fb_to_vram_d00();

    effect_copy_screen_camera_mtx(m1, m2);
    sceVu0UnitMatrix(m0);
    m0[10] = 0.002f;
    m0[5] = 0.002f;
    m0[0] = 0.002f;
    sceVu0RotMatrix(m0, m0, s2->mesh.modelRotation);
    MMI_COPY_VEC_A3(&m0[12], s2->mesh.modelPosition);
    sceVu0MulMatrix(m0, m2, m0);
    sceVu0MulMatrix(m0, m1, m0);

    for (i = 0; i < 20; i++) {
        void *q = op_oef2_a_get(&g_effect_oef2_data, 4, i);
        mesh_draw_three_pass(q, m0, g_scene_work->mesh.uv[i], 0x50, 0x80, 0x20);
    }
}

void dark_shiva_summon_crystal_draw_start(void) {
    float sp0[4];
    float sp10[4];
    MeshEffect09630 *s1 = g_scene_work;
    P8Task *s0;

    particle_mgr_free(&g_particle_mgr, &s1->objects[3]);
    MMI_COPY_VEC_A3(s1->mesh.modelRotation, s1->poses[0].rotation.f);
    MMI_COPY_VEC_A3(s1->mesh.modelPosition, s1->poses[0].position.f);
    sp0[0] = 0.0f;
    sp0[1] = -16.0f;
    sp0[2] = -2.0f;
    vec3_add_rotated_offset(s1->mesh.modelRotation, s1->mesh.modelPosition, sp0);

    s1->mesh.rotation.vectors.overlay[0] = 0;
    s1->mesh.rotation.vectors.overlay[2] = 0;
    s1->mesh.rotation.vectors.reflection[0] = -0.75f;
    s1->mesh.rotation.vectors.reflection[1] = 1.0f;
    s1->mesh.rotation.vectors.overlay[1] = 0.62831855f;
    Sg_SetFocus(0, 0x50000);
    Sg_SetFocus(1, 0x50000);

    if (MsRnd() & 1) {
        float ang1;
        float ang2;
        MMI_COPY_VEC_A3(sp10, s1->poses[0].rotation.f);
        ang1 = sp10[1] - 1.0995574f;
        if (ang1 > 3.1415927f) {
            ang1 -= 6.2831855f;
        } else if (ang1 < -3.1415927f) {
            ang1 += 6.2831855f;
        }
        sp10[1] = ang1;
        effect_target_make_scale_rot_mtx(-1, s1->transforms[0].r, sp10);
        effect_target_make_scale_rot_mtx(1, s1->transforms[1].r, sp10);

        ang2 = s1->poses[0].rotation.v.y - 1.5707964f;
        if (ang2 > 3.1415927f) {
            ang2 -= 6.2831855f;
        } else if (ang2 < -3.1415927f) {
            ang2 += 6.2831855f;
        }
        sp10[1] = ang2;
        sp0[0] = 0.0f;
        sp0[1] = 0.6f;
        sp0[2] = 1.5f;
        vec3_add_rotated_offset(sp10, s1->poses[0].position.f, sp0);
        MMI_COPY_VEC_A3(s1->poses[1].position.f, s1->poses[0].position.f);
        s1->restorePose = 1;
    } else {
        s1->restorePose = 0;
    }

    s0 = effect_task_alloc(shiva_summon_crystal_draw_task);
    effect_task_enqueue(s0);
    s1->meshTask = s0;
}
