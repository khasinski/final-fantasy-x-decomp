#include "common.h"

extern int MsCameraSetScrDpt(s32, float);

typedef struct {
    u8 *obj;
    float f4;
    float f8;
    u32 uC;
} ArgC1C0;

void EgoCam_start_depth_ramp_apply(ArgC1C0 *arg) {
    u8 *v1 = arg->obj;
    float f;
    float f4;

    if (arg->uC < 2) {
        *(float *)(v1 + 0xEC) = 1.0f;
        f = *(float *)(v1 + 0x68);
        *(float *)(v1 + 0xFC) = arg->f8;
        f4 = arg->f4;
        *(float *)(v1 + 0xCC) = f4;
        *(float *)(v1 + 0xDC) = f - f4;
        *(u16 *)(v1 + 0x9C) = (u16)arg->uC;
        {
            int r = MsCameraSetScrDpt(*(s32 *)(v1 + 0x134), f);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
    }
}
