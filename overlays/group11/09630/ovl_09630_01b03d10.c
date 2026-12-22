#include "three_pass_mesh_state.h"

typedef MeshEffect09630 MeshSceneWork;
#include "mesh_blend.inc.c"

#include "ovl_resident.h"
extern MeshEffect09630 *D_01B0C0B0;
extern void *D_01B0C0B8;
extern void *D_01B0C0BC;

void func_01B09430(s32);
void func_01B08620(void *, void *);
void effect_copy_screen_camera_mtx(void *, void *);
void func_01B06658(void *);
void func_01B02710(void);
void *func_01B04BF0(s32);
void func_01B028E0(void *, void *, void *, void *, void *, void *, s32, s32, s32);
void func_01B027F0(void);

static inline void add_angle(float *p, float d) {
    float f = *p + d;
    if (f > 3.14159274f) {
        f -= 6.28318548f;
    } else if (f < -3.14159274f) {
        f += 6.28318548f;
    }
    *p = f;
}

void ovl_09630_01b03d10(void) {
    float m_10[4][4] __attribute__((aligned(16)));
    float m_50[4][4] __attribute__((aligned(16)));
    float m_90[4][4] __attribute__((aligned(16)));
    float m_D0[4][4] __attribute__((aligned(16)));
    float m_110[4][4] __attribute__((aligned(16)));
    MeshEffect09630 *work = D_01B0C0B0;
    s32 finalWeight;
    s32 overlayWeight;
    void *s7;

    add_angle(&work->mesh.rotation.vectors.overlay[1], 0.062831856f);

    func_01B09430(0);
    sceVu0UnitMatrix(m_110);
    func_01B08620(m_110, work->mesh.rotation.vectors.overlay);
    effect_copy_screen_camera_mtx(m_10, m_50);

    advance_mesh_blend(work);
    finalWeight = work->blend.finalWeight;
    overlayWeight = work->blend.overlayWeight;
    func_01B06658(m_D0);
    func_01B02710();

    s7 = func_01B04BF0(-1);
    Ch_TextureSetImageBase(s7, -1, 15360);
    Ch_TextureSetClutBase(s7, -1, 12000);
    Ch_TextureLoadImage(s7, -1);
    Ch_TextureLoadClut(s7, -1);
    sceVu0UnitMatrix(m_90);
    func_01B08620(m_90, work->poses[0].rotation.f);
    func_01B028E0(s7, D_01B0C0B8, work->transforms[0].r, m_90, m_D0, m_110, finalWeight, overlayWeight, 1);

    s7 = func_01B04BF0(1);
    Ch_TextureSetImageBase(s7, -1, 15360);
    Ch_TextureSetClutBase(s7, -1, 12000);
    Ch_TextureLoadImage(s7, -1);
    Ch_TextureLoadClut(s7, -1);
    sceVu0UnitMatrix(m_90);
    func_01B08620(m_90, work->poses[1].rotation.f);
    func_01B028E0(s7, D_01B0C0BC, work->transforms[1].r, m_90, m_D0, m_110, finalWeight, overlayWeight, 0);
    func_01B028E0(s7, D_01B0C0BC, work->transforms[1].r, m_90, m_D0, m_110, finalWeight, overlayWeight, 1);
    func_01B027F0();
}
