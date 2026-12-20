#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "ovl_resident.h"

extern P8PppMgr D_01B0BF48;
extern MeshEffect09630 *D_01B0C0B0;

extern P8PObj *func_01B076C8(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void func_01B06598(s32, void *, void *);
extern void func_01B06018(s32, void *);
extern void func_01B05E98(s32, s32);
extern void func_01B0AD78(ColorTrack *, s32);
extern void func_01B0BAA0(Burst *, s32);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

void func_01B04640(void) {
    MeshEffect09630 *s3 = D_01B0C0B0;
    P8PObj *s2;
    u8 *v0;
    float ang1;
    float ang2;

    s2 = &s3->objects[4];
    func_01B076C8(&D_01B0BF48, s2, 0, 0, 0, 0, 0.0007f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    *(s2->rot.f + 1) = s3->heading;
    *(s2->trans.f + 1) -= 15.0f;

    s2 = &s3->objects[5];
    func_01B076C8(&D_01B0BF48, s2, 0, 0, 0, 0, 0.000525f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    ang1 = s3->heading + 0.7853982f;
    if (ang1 > 3.1415927f) {
        ang1 -= 6.2831855f;
    } else if (ang1 < -3.1415927f) {
        ang1 += 6.2831855f;
    }
    *(s2->rot.f + 1) = ang1;
    *(s2->rot.f + 2) = 0.7853982f;
    *(s2->offset.f) = 15.0f;
    *(s2->trans.f + 1) -= 15.0f;

    s2++;
    func_01B076C8(&D_01B0BF48, s2, 0, 0, 0, 0, 0.00035f);
    MMI_COPY_VEC_A3(s2->trans.f, s3->emissionPosition.f);
    ang2 = s3->heading + -0.7853982f;
    if (ang2 > 3.1415927f) {
        ang2 -= 6.2831855f;
    } else if (ang2 < -3.1415927f) {
        ang2 += 6.2831855f;
    }
    *(s2->rot.f + 1) = ang2;
    *(s2->rot.f + 2) = -0.7853982f;
    *(s2->trans.f + 1) -= 15.0f;
    *(s2->offset.f) = -15.0f;

    if (s3->restorePose == 1) {
        func_01B06598(-1, s3->transforms[0].r, s3->poses[0].rotation.f);
        MMI_COPY_VEC_A3(s3->poses[0].position.f, s3->restorePosition.f);
    }

    func_01B06018(2, s3->transforms[2].r);
    __asm__ volatile("lq $7, 0(%1)" : : "r"(s3->poses[2].rotation.f), "r"(s3->poses[0].rotation.f) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(s3->poses[2].rotation.f) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(s3->poses[2].position.f), "r"(s3->poses[0].position.f) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(s3->poses[2].position.f) : "memory");
    func_01B06598(2, s3->transforms[2].r, s3->poses[2].rotation.f);
    MMI_COPY_VEC_A3(s3->transforms[2].r[3].f, s3->poses[2].position.f);
    func_01B05E98(2, 1);

    {
        ColorTrack *v0 = &s3->flash;
        v0->start[2] = 0x80;
        v0->start[1] = 0x80;
        v0->start[0] = 0x80;
        v0->start[3] = 0x80;
        v0->end[0] = 0x80;
        v0->end[1] = 0x80;
        v0->end[2] = 0x80;
        v0->end[3] = 0;
        v0->delay = 0;
        v0->blend = 0x48;
        v0->fix = 0;
        func_01B0AD78(v0, 0x18);
    }

    {
        Burst *v0 = &s3->burst;
        v0->color[0] = 0x80;
        v0->color[1] = 0x80;
        v0->color[2] = 0x80;
        v0->color[3] = 0x30;
        v0->mode = 4;
        v0->scale = 0.05f;
        v0->phase = 0;
        v0->timer = 0;
        v0->start = 0;
        v0->end = 0;
        func_01B0BAA0(v0, 0x32);
    }

    func_00118098(0, 0);
    func_00118098(1, 0);
}
