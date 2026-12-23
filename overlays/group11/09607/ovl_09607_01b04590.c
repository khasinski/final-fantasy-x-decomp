#include "common.h"

extern float D_01B00B3C[3];
extern float D_01B00B58[3];

void dark_hellfire_ground_cam_local(float *out);

void dark_hellfire_cam_target_y50(void)
{
    float v[4];

    dark_hellfire_ground_cam_local(v);
    D_01B00B3C[0] = v[0];
    D_01B00B3C[1] = -50.0f;
    D_01B00B3C[2] = v[2];
}

void dark_hellfire_cam_target_y10(void)
{
    float v[4];

    dark_hellfire_ground_cam_local(v);
    D_01B00B58[0] = v[0];
    D_01B00B58[1] = -10.0f;
    D_01B00B58[2] = v[2];
}
