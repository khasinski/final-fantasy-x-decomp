#include "shared/three_pass_mesh_state.h"
#include "shared/math/effect_interpolation.h"

typedef MeshEffect09206 MeshSceneWork;
#include "shared/mesh_blend.inc.c"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern MeshEffect09206 *g_scene_work;
extern void *g_shiva_mdc;
extern void *g_prop_mdc;

void effect_gs_set_test_tex1_zbuf_clamp(void);
void mesh_draw_two_pass(void *, void *, void *, void *, void *, void *, s32, s32, s32);

void shiva_summon_blend_draw_task(P8Task *task) {
    float m_10[4][4] __attribute__((aligned(16)));
    float m_50[4][4] __attribute__((aligned(16)));
    float m_90[4][4] __attribute__((aligned(16)));
    float m_D0[4][4] __attribute__((aligned(16)));
    float m_110[4][4] __attribute__((aligned(16)));
    MeshEffect09206 *work = g_scene_work;
    s32 finalWeight;
    s32 overlayWeight;
    void *s7;

    wrap_angle(&work->mesh.rotation.vectors.overlay[1], 0.062831856f);

    effect_camera_get_slot(0);
    sceVu0UnitMatrix(m_110);
    mtx_rot_zxy(m_110, work->mesh.rotation.vectors.overlay);
    effect_copy_screen_camera_mtx(m_10, m_50);

    advance_mesh_blend(work);
    finalWeight = work->blend.finalWeight;
    overlayWeight = work->blend.overlayWeight;
    effect_get_light_color_mtx(m_D0);
    effect_gs_set_test_tex1_zbuf_clamp();

    s7 = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(s7, -1, 15360);
    Ch_TextureSetClutBase(s7, -1, 12000);
    Ch_TextureLoadImage(s7, -1);
    Ch_TextureLoadClut(s7, -1);
    sceVu0UnitMatrix(m_90);
    mtx_rot_zxy(m_90, work->poses[1].rotation.f);
    mesh_draw_two_pass(s7, g_shiva_mdc, work->transforms[1].r, m_90, m_D0, m_110, finalWeight, overlayWeight, 1);

    s7 = effect_target_get_handle(1);
    Ch_TextureSetImageBase(s7, -1, 15360);
    Ch_TextureSetClutBase(s7, -1, 12000);
    Ch_TextureLoadImage(s7, -1);
    Ch_TextureLoadClut(s7, -1);
    sceVu0UnitMatrix(m_90);
    mtx_rot_zxy(m_90, work->poses[2].rotation.f);
    mesh_draw_two_pass(s7, g_prop_mdc, work->transforms[2].r, m_90, m_D0, m_110, finalWeight, overlayWeight, 0);
    mesh_draw_two_pass(s7, g_prop_mdc, work->transforms[2].r, m_90, m_D0, m_110, finalWeight, overlayWeight, 1);
    effect_gs_restore_test_zbuf();
}
