#include "common.h"

#include "shared/battle/resident_api.h"
void earthquake_yaw_to_dir(float *out, s32 angle)
{
    float mat[16];

    pppGetRotMatrixY(mat, -angle);
    out[0] = 1.0f;
    out[3] = 1.0f;
    out[1] = out[2] = 0.0f;
    sceVu0ApplyMatrix(out, mat, out);
}
