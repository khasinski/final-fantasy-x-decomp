#include "shared/camera/camera_math.h"
#include "effect_interpolation.h"

/* Direction-to-angles and offset-by-rotation helpers (family F8, TU rank 14 part 2). */

void vec3_dir_to_pitch_yaw(float out[3], float from[3], float to[3])
{
    float dz = to[2] - from[2];
    float dx = to[0] - from[0];
    float dy = to[1] - from[1];

    out[0] = atan2f(dy, sqrt(dx * dx + dz * dz));
    out[1] = wrapped_angle(4.712389f - atan2f(dz, dx));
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
