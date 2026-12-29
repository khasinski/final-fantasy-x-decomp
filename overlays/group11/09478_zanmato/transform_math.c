#include "common.h"

extern void sceVu0ScaleVectorXYZ(void *, void *, float);

void mtx_scale_xyz(u8 *mtx, float scale) {
    sceVu0ScaleVectorXYZ(mtx, mtx, scale);
    sceVu0ScaleVectorXYZ(mtx + 16, mtx + 16, scale);
    sceVu0ScaleVectorXYZ(mtx + 32, mtx + 32, scale);
}

float angle_unwrap_signed(float reference, float angle) {
    if (reference < 0.0f) {
        if (angle > 0.0f && angle - reference > 3.1415927410125732f) {
            angle = -3.1415927410125732f - (3.1415927410125732f - angle);
        }
    } else if (angle < 0.0f) {
        if (reference - angle > 3.1415927410125732f) {
            angle = (angle + 3.1415927410125732f) + 3.1415927410125732f;
        }
    }
    return angle;
}

float angle_unwrap_near(float reference, float angle) {
    if (angle < reference) {
        reference -= angle;
        if (reference > 3.1415927410125732f) {
            reference = angle + 6.2831854820251465f;
        } else {
            reference = angle;
        }
    } else {
        reference = angle - reference;
        if (reference > 3.1415927410125732f) {
            reference = angle - 6.2831854820251465f;
        } else {
            reference = angle;
        }
    }
    return reference;
}
