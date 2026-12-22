#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad0[0x48];
    float unk48;
    u8 pad4C[4];
    Vec4 unk50;
    Vec4 unk60;
    u8 unk70[0x40];
    u8 unkB0[0x40];
    u8 unkF0[0x1C];
    u8 unk10C[0x30];
    float unk13C;
    s32 unk140;
    u8 unk144;
    u8 pad145;
    s8 unk146;
} Unk9008;

extern s32 D_01B10074;

extern void MsCameraSetRect(s32, s32, void *);
extern void MsCameraSetRoll(s32, float);
extern void func_01B09670(void *, void *);
extern void func_01B09BC8(void *, void *);
extern void func_01B09D38(void *, void *);
extern void func_01B09DE0(void *);

void func_01B09008(Unk9008 *arg0) {
    Vec4 v0;
    Vec4 v1;

    if (Sg_GetCurExecFrames() != 0) {
        func_01B09670(arg0->unkB0, &arg0->unk60);
        func_01B09670(arg0->unk70, &arg0->unk50);
        func_01B09BC8(arg0->unkF0, &arg0->unk48);
        func_01B09D38(arg0->unk10C, &arg0->unk13C);
        switch (arg0->unk144) {
        case 0:
            break;
        case 1:
            func_01B09DE0(arg0);
            break;
        }
    }

    if (arg0->unk140 == 1) {
        s32 p;
        if (arg0->unk146 == 0) {
            MMI_COPY_VEC_A3(&v0, &arg0->unk50);
            MMI_COPY_VEC_A3(&v1, &arg0->unk60);
        } else {
            sceVu0ApplyMatrix(&v0, arg0, &arg0->unk50);
            sceVu0ApplyMatrix(&v1, arg0, &arg0->unk60);
        }
        p = D_01B10074;
        MsCameraSetRect(p, 1, &v0);
        MsCameraSetRect(p, 0, &v1);
        MsCameraSetRoll(p, arg0->unk48);
        MsCameraSetScrDpt(p, arg0->unk13C);
    }
}
