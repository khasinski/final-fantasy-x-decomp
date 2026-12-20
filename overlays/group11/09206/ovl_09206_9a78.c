#include "p9_camera.h"
#include "vu0.h"

#include "ovl_resident.h"
extern int D_01B115A4;

void func_01B0A0E0(P9Track *a0, P9Vec *a1);
void func_01B0A638(P9Ramp *a0, float *a1);
void func_01B0A7A8(P9Ramp *a0, float *a1);
void func_01B0A850(P9Camera *a0);
void func_001A7840(int cam, s32 a1, P9Vec *a2);
void func_001A8128(int cam, float f0);

void func_01B09A78(P9Camera *a0)
{
    P9Vec v0;
    P9Vec v1;

    func_01B0A0E0(&a0->track[1], &a0->ref0);
    func_01B0A0E0(&a0->track[0], &a0->ref1);
    func_01B0A638(&a0->ramp[0], &a0->roll);
    func_01B0A7A8(&a0->ramp[1], &a0->screenDepth);

    switch (a0->shakeMode) {
    case 0:
        break;
    case 1:
        func_01B0A850(a0);
        break;
    }

    if (a0->active == 1) {
        int cam;

        if (a0->useTransform == 0) {
            MMI_COPY_LQ_A3(&v0, &a0->ref1);
            MMI_COPY_SQ_A3(&v0);
            MMI_COPY_LQ_A3(&v1, &a0->ref0);
            MMI_COPY_SQ_A3(&v1);
        } else {
            func_002DCE08(&v0, a0, &a0->ref1);
            func_002DCE08(&v1, a0, &a0->ref0);
        }

        cam = D_01B115A4;
        func_001A7840(cam, 1, &v0);
        func_001A7840(cam, 0, &v1);
        func_001A8128(cam, a0->roll);
        func_001A81E8(cam, a0->screenDepth);
    }
}
