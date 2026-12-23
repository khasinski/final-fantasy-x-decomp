#include "common.h"

extern float D_01B008C8[3];
extern void diamond_dust_focus_to_cam_local(float *);

void diamond_dust_set_cam_ref_low(void)
{
    float v[4];

    diamond_dust_focus_to_cam_local(v);
    D_01B008C8[0] = v[0];
    D_01B008C8[1] = -4.0f;
    D_01B008C8[2] = v[2];
}
