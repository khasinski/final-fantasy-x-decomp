#include "common.h"
#include "shared/battle/resident_api.h"

extern void mtx_look_dir(void *, void *);

void mtx_flatten_yaw_copy_pos(u8 *dst, u8 *src) {
    float v[4];

    sceVu0CopyVector(v, src + 32);
    v[1] = 0.0f;
    mtx_look_dir(dst, v);
    sceVu0CopyVector(dst + 48, src + 48);
}
