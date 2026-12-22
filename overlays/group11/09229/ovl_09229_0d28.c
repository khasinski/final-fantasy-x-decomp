#include "common.h"

#include "ovl_resident.h"
void ovl_09229_0d28(float *out, s32 angle)
{
    float mat[16];

    pppGetRotMatrixY(mat, -angle);
    out[0] = 1.0f;
    out[3] = 1.0f;
    out[1] = out[2] = 0.0f;
    sceVu0ApplyMatrix(out, mat, out);
}
