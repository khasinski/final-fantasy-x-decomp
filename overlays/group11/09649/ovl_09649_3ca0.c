#include "common.h"

extern float g_hit_camera_target[];

extern void hellfire_targets_center_cam_local(void *);

void hellfire_update_cam_target_xz(void)
{
    float v[4];

    hellfire_targets_center_cam_local(v);
    g_hit_camera_target[0] = v[0];
    g_hit_camera_target[2] = v[2];
}
