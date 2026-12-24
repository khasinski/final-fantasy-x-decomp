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

extern s32 g_effect_camera_id;

extern void MsCameraSetRect(s32, s32, void *);
extern void MsCameraSetRoll(s32, float);
extern void effect_camera_track_step(void *, void *);
extern void effect_camera_roll_step(void *, void *);
extern void effect_camera_depth_step(void *, void *);
extern void effect_camera_shake_apply(void *);

void effect_camera_update_gated(Unk9008 *arg0) {
    Vec4 v0;
    Vec4 v1;

    if (Sg_GetCurExecFrames() != 0) {
        effect_camera_track_step(arg0->unkB0, &arg0->unk60);
        effect_camera_track_step(arg0->unk70, &arg0->unk50);
        effect_camera_roll_step(arg0->unkF0, &arg0->unk48);
        effect_camera_depth_step(arg0->unk10C, &arg0->unk13C);
        switch (arg0->unk144) {
        case 0:
            break;
        case 1:
            effect_camera_shake_apply(arg0);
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
        p = g_effect_camera_id;
        MsCameraSetRect(p, 1, &v0);
        MsCameraSetRect(p, 0, &v1);
        MsCameraSetRoll(p, arg0->unk48);
        MsCameraSetScrDpt(p, arg0->unk13C);
    }
}
