#include "common.h"

float ratio_clamped(int a, int b)
{
    if (a <= 0) {
        return 0.0f;
    }
    if (a >= b) {
        return 1.0f;
    }
    return (float)a / (float)b;
}
