#include "common.h"

extern float D_01B009F4[];
extern void dark_hellfire_ground_cam_local(float *);

void dark_hellfire_cam_target_y28(void)
{
    float v[4];

    dark_hellfire_ground_cam_local(v);
    D_01B009F4[0] = v[0];
    D_01B009F4[1] = -28.0f;
    D_01B009F4[2] = v[2];
}
