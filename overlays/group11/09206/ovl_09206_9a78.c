#include "effect_camera.h"
#include "vu0.h"

#include "ovl_resident.h"
extern int D_01B115A4;

void func_01B0A0E0(EffectTrack *a0, EffectVec *a1);
void func_01B0A638(EffectRamp *a0, float *a1);
void func_01B0A7A8(EffectRamp *a0, float *a1);
void func_01B0A850(EffectCamera *a0);
void MsCameraSetRect(int cam, s32 a1, EffectVec *a2);
void MsCameraSetRoll(int cam, float f0);

void func_01B09A78(EffectCamera *a0)
{
    EffectVec v0;
    EffectVec v1;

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
            MMI_COPY_VEC_A3(&v0, &a0->ref1);
            MMI_COPY_VEC_A3(&v1, &a0->ref0);
        } else {
            sceVu0ApplyMatrix(&v0, a0, &a0->ref1);
            sceVu0ApplyMatrix(&v1, a0, &a0->ref0);
        }

        cam = D_01B115A4;
        MsCameraSetRect(cam, 1, &v0);
        MsCameraSetRect(cam, 0, &v1);
        MsCameraSetRoll(cam, a0->roll);
        MsCameraSetScrDpt(cam, a0->screenDepth);
    }
}
