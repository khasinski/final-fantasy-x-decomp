/* Shared P6 -O0 helper: VU0 vec3 add (64B, -O0). */
#include "shared/ego/effect_scheduler.h"
#include "shared/draw/vu0_overlay.h"

void ego_vec3_add(register float *v0, register float *v1, register float *v2)
{
    OVL_VEC3_ADD(v0, v1, v2);
}
