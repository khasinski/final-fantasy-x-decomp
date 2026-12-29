/* Shared P6 -O0 helper (117 instances): VU0 scalar sqrtf. */
#include "shared/ego/effect_scheduler.h"
#include "shared/draw/vu0_overlay.h"

float ego_sqrtf(register float x)
{
    float buf[4];

    buf[1] = x;
    OVL_SQRT_Y(x, buf);
    return x;
}
