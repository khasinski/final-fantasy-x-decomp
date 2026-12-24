#include "common.h"

extern float g_low_camera_target[3];
extern void diamond_dust_focus_to_cam_local(float *);

void diamond_dust_set_cam_ref_low(void)
{
    float v[4];

    diamond_dust_focus_to_cam_local(v);
    g_low_camera_target[0] = v[0];
    g_low_camera_target[1] = -4.0f;
    g_low_camera_target[2] = v[2];
}
