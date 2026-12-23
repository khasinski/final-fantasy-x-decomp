#include "common.h"

#include "ovl_resident.h"
extern void (*D_01B19C80)(void *, void *);
extern float D_01B00738;

typedef struct {
    u8 *obj;
    float *out;
} ArgF1C0;

void EgoLzrMv_get_ground_point(ArgF1C0 *a0)
{
    float m[16];
    float v[4];
    u8 *s0 = a0->obj;

    v[1] = 10.0f;
    v[0] = 5.0f;
    v[3] = 1.0f;
    v[2] = 0.0f;
    D_01B19C80(m, s0 + 0x50);
    sceVu0CopyVector(&m[12], s0 + 0x30);
    sceVu0MulMatrix(m, *(u8 **)(s0 + 0x70) + 0xA0, m);
    sceVu0ApplyMatrix(a0->out, m, v);
    a0->out[1] = D_01B00738;
}
