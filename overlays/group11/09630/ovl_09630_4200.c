#include "three_pass_mesh_state.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern P8PppMgr D_01B0BF48;
extern MeshEffect09630 *D_01B0C0B0;

extern void func_01B02538(void);
extern void func_01B06478(void *, void *);
extern void func_002DD3C0(void *, void *, float *);
extern void func_01B01840(void *, void *, void *, s32, s32, s32);
extern void func_01B07B38(void *, void *);
extern P8Task *func_01B07368(P8TaskFn);
extern void func_01B07530(P8Task *);

void func_01B04200(P8Task *task) {
    float m0[16];
    float m1[16];
    float m2[16];
    MeshEffect09630 *s2 = D_01B0C0B0;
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
    func_01B02538();

    func_01B06478(m1, m2);
    func_002DD128(m0);
    m0[10] = 0.002f;
    m0[5] = 0.002f;
    m0[0] = 0.002f;
    func_002DD3C0(m0, m0, s2->mesh.modelRotation);
    MMI_COPY_VEC_A3(&m0[12], s2->mesh.modelPosition);
    func_002DCE38(m0, m2, m0);
    func_002DCE38(m0, m1, m0);

    for (i = 0; i < 20; i++) {
        void *q = func_002B49A0(D_01B11810, 4, i);
        func_01B01840(q, m0, D_01B0C0B0->mesh.uv[i], 0x50, 0x80, 0x20);
    }
}

void func_01B04380(void) {
    float sp0[4];
    float sp10[4];
    MeshEffect09630 *s1 = D_01B0C0B0;
    P8Task *s0;

    func_01B07B38(&D_01B0BF48, &s1->objects[3]);
    __asm__ volatile("lq $7, 0(%1)" : : "r"(s1->mesh.modelRotation), "r"(s1->poses[0].rotation.f) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(s1->mesh.modelRotation) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(s1->mesh.modelPosition), "r"(s1->poses[0].position.f) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(s1->mesh.modelPosition) : "memory");
    sp0[0] = 0.0f;
    sp0[1] = -16.0f;
    sp0[2] = -2.0f;
    func_01B08500(s1->mesh.modelRotation, s1->mesh.modelPosition, sp0);

    s1->mesh.rotation.vectors.overlay[0] = 0;
    s1->mesh.rotation.vectors.overlay[2] = 0;
    s1->mesh.rotation.vectors.reflection[0] = -0.75f;
    s1->mesh.rotation.vectors.reflection[1] = 1.0f;
    s1->mesh.rotation.vectors.overlay[1] = 0.62831855f;
    func_00118098(0, 0x50000);
    func_00118098(1, 0x50000);

    if (func_001ACEA0() & 1) {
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
        func_01B06598(-1, s1->transforms[0].r, sp10);
        func_01B06598(1, s1->transforms[1].r, sp10);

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
        func_01B08500(sp10, s1->poses[0].position.f, sp0);
        MMI_COPY_VEC_A3(s1->poses[1].position.f, s1->poses[0].position.f);
        s1->restorePose = 1;
    } else {
        s1->restorePose = 0;
    }

    s0 = func_01B07368(func_01B04200);
    func_01B07530(s0);
    s1->meshTask = s0;
}
