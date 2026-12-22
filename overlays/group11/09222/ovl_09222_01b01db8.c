#include "common.h"
#include "vu0.h"
#include "vu0_overlay.h"

s32 ovl_09222_01b01db8(float c, float a, float b, s32 pickMax, float *out)
{
    float tmp[4];
    float f05 = 0.5f;
    float f40 = 4.0f;
    float halfA = a * f05;
    float disc = b * b - (halfA * f40) * (-c);
    float sd;
    float inv2a;
    float t1;
    float t2;

    if (disc < 0.0f) {
        return 0;
    }

    tmp[1] = disc;
    OVL_SQRT_Y_BEGIN(tmp);
    {
        u32 q;
        OVL_GET_Q(q);
        __asm__ volatile("mtc1 %1, %0" : "=f"(sd) : "r"(q));
    }

    t2 = -b + sd;
    t1 = -b - sd;
    inv2a = 1.0f / (halfA + halfA);
    t1 *= inv2a;
    t2 *= inv2a;

    if (pickMax != 0) {
        if (t1 < t2) {
            if (t2 > 0.0f) {
                *out = t2;
            } else if (t1 > 0.0f) {
                *out = t1;
            } else {
                return 0;
            }
        } else {
            if (t1 > 0.0f) {
                *out = t1;
            } else if (t2 > 0.0f) {
                *out = t2;
            } else {
                return 0;
            }
        }
    } else {
        if (t2 < t1) {
            if (t2 > 0.0f) {
                *out = t2;
            } else if (t1 > 0.0f) {
                *out = t1;
            } else {
                return 0;
            }
        } else {
            if (t1 > 0.0f) {
                *out = t1;
            } else if (t2 > 0.0f) {
                *out = t2;
            } else {
                return 0;
            }
        }
    }
    return 1;
}
