#include "common.h"

extern float D_01B00820[];

extern void hellfire_targets_center_cam_local(void *);

void hellfire_update_cam_target_xz(void)
{
    float v[4];

    hellfire_targets_center_cam_local(v);
    D_01B00820[0] = v[0];
    D_01B00820[2] = v[2];
}
