#include "common.h"
#include "../../three_pass_mesh_state.h"

#include "vector_ops.h"
#include "ovl_resident.h"
extern MeshEffect09206 *g_scene_work;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void sceVu0RotMatrix(void *, void *, float *);
extern void mesh_draw_three_pass(void *, void *, void *, s32, s32, s32);
extern void effect_gs_copy_fb_to_vram_d00(void);
extern void effect_copy_screen_camera_mtx(void *, void *);

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

void shiva_summon_crystal_draw_task(P8Task *task)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    MeshEffect09206 *s2 = g_scene_work;
    s32 i;

    wrap_angle(&s2->mesh.rotation.vectors.reflection[1], 0.015707964f);
    effect_gs_copy_fb_to_vram_d00();
    effect_copy_screen_camera_mtx(m1, m2);
    sceVu0UnitMatrix(m0);
    m0[2][2] = 0.002f;
    m0[1][1] = 0.002f;
    m0[0][0] = 0.002f;
    sceVu0RotMatrix(m0, m0, s2->mesh.modelRotation);
    copy_vec(m0[3], s2->mesh.modelPosition);
    sceVu0MulMatrix(m0, m2, m0);
    sceVu0MulMatrix(m0, m1, m0);
    for (i = 0; i < 20; i++) {
        mesh_draw_three_pass(op_oef2_a_get(&g_effect_oef2_data, 4, i), m0, g_scene_work->mesh.uv[i], 0x50, 0x80, 0x20);
    }
}
