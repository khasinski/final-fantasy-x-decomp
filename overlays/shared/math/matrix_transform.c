#include "shared/camera/camera_math.h"

/* Matrix helpers (family F8, TU rank 14 part 3, position independent). */

void mtx_rot_zxy(float m[4][4], float rot[3])
{
    sceVu0RotMatrixZ(m, m, rot[2]);
    sceVu0RotMatrixX(m, m, rot[0]);
    sceVu0RotMatrixY(m, m, rot[1]);
}

void mtx_scale_xyz(float m[4][4], float s)
{
    sceVu0ScaleVectorXYZ(m[0], m[0], s);
    sceVu0ScaleVectorXYZ(m[1], m[1], s);
    sceVu0ScaleVectorXYZ(m[2], m[2], s);
}
