#include "common.h"

extern float D_01B007FC[3];
extern float D_01B00814[3];

extern void diamond_dust_focus_to_cam_local(float *);

void diamond_dust_short_set_cam_shatter_view(void) {
    float v[4];
    float *p;

    diamond_dust_focus_to_cam_local(v);
    p = D_01B007FC;
    p[0] = v[0] + 15.0f;
    p[1] = v[1] - 14.0f;
    p[2] = v[2] + 151.0f;
    p = D_01B00814;
    p[0] = v[0] - 0.0f;
    p[1] = v[1] - 28.0f;
    p[2] = v[2] - 0.0f;
}
