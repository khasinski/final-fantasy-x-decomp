#include "common.h"

extern float g_shatter_eye_end_key[3];
extern float g_shatter_target_end_key[3];

extern void diamond_dust_focus_to_cam_local(float *);

void diamond_dust_short_set_cam_shatter_view(void) {
    float v[4];
    float *p;

    diamond_dust_focus_to_cam_local(v);
    p = g_shatter_eye_end_key;
    p[0] = v[0] + 15.0f;
    p[1] = v[1] - 14.0f;
    p[2] = v[2] + 151.0f;
    p = g_shatter_target_end_key;
    p[0] = v[0] - 0.0f;
    p[1] = v[1] - 28.0f;
    p[2] = v[2] - 0.0f;
}
