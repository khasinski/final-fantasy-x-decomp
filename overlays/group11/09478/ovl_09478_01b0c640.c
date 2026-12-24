#include "common.h"

extern void sceVu0ScaleVectorXYZ(void *, void *, float);

void mtx_scale_xyz(u8 *mtx, float scale) {
    sceVu0ScaleVectorXYZ(mtx, mtx, scale);
    sceVu0ScaleVectorXYZ(mtx + 16, mtx + 16, scale);
    sceVu0ScaleVectorXYZ(mtx + 32, mtx + 32, scale);
}

float angle_unwrap_signed(float a, float b) {
    if (a < 0.0f) {
        if (b > 0.0f && b - a > 3.1415927410125732f) {
            b = -3.1415927410125732f - (3.1415927410125732f - b);
        }
    } else if (b < 0.0f) {
        if (a - b > 3.1415927410125732f) {
            b = (b + 3.1415927410125732f) + 3.1415927410125732f;
        }
    }
    return b;
}

float angle_unwrap_near(float a, float b) {
    if (b < a) {
        a -= b;
        if (a > 3.1415927410125732f) {
            a = b + 6.2831854820251465f;
        } else {
            a = b;
        }
    } else {
        a = b - a;
        if (a > 3.1415927410125732f) {
            a = b - 6.2831854820251465f;
        } else {
            a = b;
        }
    }
    return a;
}
