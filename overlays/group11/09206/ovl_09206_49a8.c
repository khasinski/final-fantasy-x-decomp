#include "three_pass_mesh_state.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

extern MeshEffect09206 *D_01B0C888;
extern P8PppMgr D_01B0C700;

extern P8PObj *fn_01b07e80(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void fn_01b06d50(s32, void *, void *);
void fn_01b067d0(s32, void *);
void fn_01b06650(s32, s32);
void fn_01b0b530(ColorTrack *, s32);
void fn_01b0c258(Burst *, s32);
void func_00118098(s32, s32);

void ovl_09206_49a8(void) {
    MeshEffect09206 *s3 = D_01B0C888;
    P8PObj *s2 = &s3->objects[4];
    float a, b;

    fn_01b07e80(&D_01B0C700, s2, 0, 0, 0, 0, 0.0007f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    *(s2->rot.f + 1) = s3->heading;
    *(s2->trans.f + 1) -= 15.0f;

    s2 = &s3->objects[5];
    fn_01b07e80(&D_01B0C700, s2, 0, 0, 0, 0, 0.000525f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    a = s3->heading + 0.785398185f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    *(s2->rot.f + 1) = a;
    *(s2->rot.f + 2) = 0.785398185f;
    *(s2->offset.f) = 15.0f;
    *(s2->trans.f + 1) -= 15.0f;

    s2++;
    fn_01b07e80(&D_01B0C700, s2, 0, 0, 0, 0, 0.00035f);
    copy_vec(s2->trans.f, s3->emissionPosition.f);
    b = s3->heading + -0.785398185f;
    if (b > 3.14159274f) {
        b -= 6.28318548f;
    } else if (b < -3.14159274f) {
        b += 6.28318548f;
    }
    *(s2->rot.f + 1) = b;
    *(s2->rot.f + 2) = -0.785398185f;
    *(s2->trans.f + 1) -= 15.0f;
    *(s2->offset.f) = -15.0f;

    if (s3->restorePose == 1) {
        fn_01b06d50(-1, s3->transforms[1].r, s3->poses[1].rotation.f);
        copy_vec(s3->poses[1].position.f, s3->restorePosition.f);
    }

    fn_01b067d0(2, s3->transforms[3].r);
    copy_vec(s3->poses[3].rotation.f, s3->poses[1].rotation.f);
    copy_vec(s3->poses[3].position.f, s3->poses[1].position.f);
    fn_01b06d50(2, s3->transforms[3].r, s3->poses[3].rotation.f);
    copy_vec(s3->transforms[3].r[3].f, s3->poses[3].position.f);
    fn_01b06650(2, 1);

    {
        ColorTrack *v0 = &s3->flash;
        v0->start[2] = 128;
        v0->start[1] = 128;
        v0->start[0] = 128;
        v0->start[3] = 128;
        v0->end[0] = 128;
        v0->end[1] = 128;
        v0->end[2] = 128;
        v0->blend = 72;
        v0->end[3] = 0;
        v0->delay = 0;
        v0->fix = 0;
        fn_01b0b530(v0, 24);
    }

    {
        Burst *v0 = &s3->burst;
        v0->color[0] = 128;
        v0->color[1] = 128;
        v0->color[2] = 128;
        v0->color[3] = 48;
        v0->mode = 4;
        v0->scale = 0.05f;
        v0->phase = 0;
        v0->timer = 0;
        v0->start = 0;
        v0->end = 0;
        fn_01b0c258(v0, 50);
    }

    func_00118098(0, 0);
    func_00118098(1, 0);
}
