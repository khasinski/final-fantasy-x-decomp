/* Shared P6 -O0 helper (117 instances): VU0 scalar sqrtf. */
#include "ego_runtime.h"
#include "vu0_overlay.h"

float ego_sqrtf(register float x)
{
    float buf[4];

    buf[1] = x;
    OVL_SQRT_Y(x, buf);
    return x;
}
