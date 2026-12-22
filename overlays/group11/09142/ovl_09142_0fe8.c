#include "common.h"
#include "ovl_resident.h"

extern void func_01B02F20(void *, void *);

void func_01B00FE8(u8 *dst, u8 *src) {
    float v[4];

    sceVu0CopyVector(v, src + 32);
    v[1] = 0.0f;
    func_01B02F20(dst, v);
    sceVu0CopyVector(dst + 48, src + 48);
}
