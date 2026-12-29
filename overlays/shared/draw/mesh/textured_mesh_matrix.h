#ifndef FFX_TEXTURED_MESH_MATRIX_H
#define FFX_TEXTURED_MESH_MATRIX_H

#include "shared/draw/vu0_overlay.h"

/* out = left * right */
static inline void multiply_matrix(float out[][4], float left[][4], float right[][4])
{
    OVL_MUL_MATRIX_VF31(out, left, right);
}

#endif
