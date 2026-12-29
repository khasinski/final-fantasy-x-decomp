#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

float vu0_vec3_length_xz(register void *vec)
{
    float ret;
    int v0;

    OVL_LENGTH_XZ(ret, vec);
    return ret;
}
