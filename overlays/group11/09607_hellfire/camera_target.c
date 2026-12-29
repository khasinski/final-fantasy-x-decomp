#include "common.h"

extern float g_beam_camera_target_end[];
extern void dark_hellfire_ground_cam_local(float *);

void dark_hellfire_cam_target_y28(void)
{
    float v[4];

    dark_hellfire_ground_cam_local(v);
    g_beam_camera_target_end[0] = v[0];
    g_beam_camera_target_end[1] = -28.0f;
    g_beam_camera_target_end[2] = v[2];
}
