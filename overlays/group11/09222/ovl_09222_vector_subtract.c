#include "vector_ops.h"

void func_01B08A60(register float *dst, register const float *left,
                   register const float *right)
{
    OVL_VEC3_SUB(dst, left, right);
}
