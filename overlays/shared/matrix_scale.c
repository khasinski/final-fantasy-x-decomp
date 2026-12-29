/* Overlay 09559: rank 696 matrix 3x3 scale helper (0x01B049B8..0x01B04A10). */
#include "common.h"

void sceVu0ScaleVector(void *, void *, float);

void mtx_scale_3x3(float (*dst)[4], float (*src)[4], float scale) {
    sceVu0ScaleVector(dst[0], src[0], scale);
    sceVu0ScaleVector(dst[1], src[1], scale);
    sceVu0ScaleVector(dst[2], src[2], scale);
}
