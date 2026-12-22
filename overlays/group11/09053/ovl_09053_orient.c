#include "p9_overlay.h"

/* Direction-to-angles and offset-by-rotation helpers (family F8, TU rank 14 part 2). */

void vec3_dir_to_pitch_yaw(float out[3], float from[3], float to[3])
{
    float dz = to[2] - from[2];
    float dx = to[0] - from[0];
    float dy = to[1] - from[1];
    float a;

    out[0] = func_002E94A0(dy, func_002E9290(dx * dx + dz * dz));
    a = 4.712389f - func_002E94A0(dz, dx);
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    out[1] = a;
    out[2] = 0.0f;
}

void vec3_add_rotated_offset(float rot[2], float pos[4], float ofs[4])
{
    float m[4][4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, rot[0]);
    sceVu0RotMatrixY(m, m, rot[1]);
    ofs[3] = 1.0f;
    sceVu0ApplyMatrix(v, m, ofs);
    sceVu0AddVector(pos, pos, v);
    pos[3] = 1.0f;
}
