#include "vector_ops.h"

void vu0_vec3_sub(register float *dst, register const float *left,
                   register const float *right)
{
    OVL_VEC3_SUB(dst, left, right);
}
