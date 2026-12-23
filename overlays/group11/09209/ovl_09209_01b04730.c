#include "common.h"

extern float g_close_camera_target[];
extern void diamond_dust_focus_to_cam_local(void *);

void diamond_dust_set_cam_track_close(void)
{
    float v[4];

    diamond_dust_focus_to_cam_local(v);
    g_close_camera_target[0] = v[0] + 0.6442f;
    g_close_camera_target[1] = v[1] - 20.0f;
    g_close_camera_target[2] = v[2] + 9.7999f;
}
