#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "externs.h"

extern s32 D_01B0C064;
extern s32 D_01B0C084;
extern s32 D_01B0C0A4;
extern MeshEffect09630 *D_01B0C0B0;

extern void func_01B04DA8(s32, void *, s32);
extern float func_01B04C80(s32);
extern void func_01B06018(s32, void *);
extern void func_01B05B10(s32, s32);
extern void func_01B05A70(s32, s32);
extern void func_01B059E8(s32, s32);
extern void func_01B01060(void);

void func_01B036E8(void) {
    float sp0[4];
    float sp10[4];
    float sp20[4];
    MeshEffect09630 *s0 = D_01B0C0B0;

    func_01B04DA8(-1, sp0, 0);
    MMI_COPY_VEC_A3(s0->origin.f, sp0);
    sp10[0] = 0.0f;
    sp10[1] = func_01B04C80(-1);
    sp10[2] = 0.0f;
    sp10[3] = 0.0f;
    __asm__ volatile("lq $7, 0(%1)" : : "r"(s0->poses[0].rotation.f), "r"(sp10) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(s0->poses[0].rotation.f) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(s0->poses[0].position.f), "r"(sp0) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(s0->poses[0].position.f) : "memory");
    func_01B06018(-1, s0->transforms[0].r);
    func_01B06598(-1, s0->transforms[0].r, sp10);
    MMI_COPY_VEC_A3(s0->transforms[0].r[3].f, s0->poses[0].position.f);
    func_01B05B10(-1, 1);
    func_01B05A70(-1, 0);
    func_01B059E8(-1, 0);

    s0->heading = sp10[1];
    MMI_COPY_VEC_A3(s0->emissionPosition.f, sp0);
    sp20[0] = 0.0f;
    sp20[1] = 0.0f;
    sp20[2] = 15.0f;
    func_01B08500(sp10, s0->emissionPosition.f, sp20);

    MMI_COPY_VEC_A3(s0->restorePosition.f, sp0);
    sp20[0] = 0.0f;
    sp20[1] = 0.0f;
    sp20[2] = 24.0f;
    func_01B08500(sp10, s0->restorePosition.f, sp20);

    func_01B01060();
    s0->finished = 0;
    s0->mesh.rotation.values[0] = 0.0f;
    s0->mesh.rotation.values[1] = 0.0f;
    s0->mesh.rotation.values[2] = 0.0f;
    s0->mesh.rotation.values[3] = 0.0f;
    s0->mesh.rotation.values[4] = 0.0f;
    s0->mesh.rotation.values[5] = 0.0f;
    s0->mesh.rotation.values[6] = 0.0f;
    s0->mesh.rotation.values[7] = 0.0f;
    s0->mesh.rotation.values[8] = 0.0f;
    s0->mesh.rotation.values[9] = 0.0f;
    s0->mesh.rotation.values[10] = 0.0f;
    s0->mesh.rotation.values[11] = 0.0f;
    s0->drawTask = 0;
    D_01B0C064 = 1;
    s0->meshTask = 0;
    D_01B0C084 = 1;
    D_01B0C0A4 = 1;
}
