#include "common.h"
#include "ovl_resident.h"

extern void mtx_look_dir(void *, void *);

void func_01B00FE8(u8 *dst, u8 *src) {
    float v[4];

    sceVu0CopyVector(v, src + 32);
    v[1] = 0.0f;
    mtx_look_dir(dst, v);
    sceVu0CopyVector(dst + 48, src + 48);
}
