/* Shared P6 -O0 helper (118 instances): VU0 3-component vector scale. */
#include "shared/ego/effect_scheduler.h"
#include "shared/draw/vu0_overlay.h"

void ego_vec3_scale(register void *dst, register void *src, register float s)
{
    VU0_KE_SCALE_XYZ(dst, src, s);
}
