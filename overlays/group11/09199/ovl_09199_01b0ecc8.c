#include "common.h"

typedef struct {
    u8 *obj;
    s32 val;
} ArgECC8_09199_01b0ecc8;

void EgoCam_set_roll_rad(ArgECC8_09199_01b0ecc8 *a)
{
    s32 v = a->val;
    u8 *o = a->obj;
    float f = (float)(v << 15) / 3.1415927f;
    *(u32 *)(o + 0x78) = 0;
    *(float *)(o + 0x8C) = (float)v;
    *(float *)(o + 0x7C) = (float)v;
    *(s16 *)(o + 0x94) = (s16)f;
}
