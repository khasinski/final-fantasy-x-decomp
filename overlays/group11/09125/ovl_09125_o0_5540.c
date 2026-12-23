/* Shared P6 -O0 helper: VU0 3-component vector length. */
#include "p6_overlay.h"
#include "vu0_overlay.h"

float ego_vec3_len(register void *v)
{
    float res;

    OVL_LENGTH_XYZ_V0(res, v);
    return res;
}
