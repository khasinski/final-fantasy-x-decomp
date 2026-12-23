#include "common.h"

extern float D_01B009F0[];
extern void diamond_dust_focus_to_cam_local(void *);

void diamond_dust_set_cam_track_close(void)
{
    float v[4];

    diamond_dust_focus_to_cam_local(v);
    D_01B009F0[0] = v[0] + 0.6442f;
    D_01B009F0[1] = v[1] - 20.0f;
    D_01B009F0[2] = v[2] + 9.7999f;
}
