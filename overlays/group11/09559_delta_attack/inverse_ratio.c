#include "common.h"

float ratio_clamped_inv(int a, int b)
{
    if (a <= 0) {
        return 1.0f;
    }
    if (a >= b) {
        return 0.0f;
    }
    return (float)(b - a) / (float)b;
}
