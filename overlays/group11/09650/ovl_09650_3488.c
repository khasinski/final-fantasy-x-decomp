#include "common.h"

extern float g_shatter_eye_end_key[3];
extern float g_shatter_target_end_key[3];

extern void diamond_dust_focus_to_cam_local(float *);

void diamond_dust_short_set_cam_shatter_view(void) {
    float focus[4];
    float *key;

    diamond_dust_focus_to_cam_local(focus);
    key = g_shatter_eye_end_key;
    key[0] = focus[0] + 15.0f;
    key[1] = focus[1] - 14.0f;
    key[2] = focus[2] + 151.0f;
    key = g_shatter_target_end_key;
    key[0] = focus[0] - 0.0f;
    key[1] = focus[1] - 28.0f;
    key[2] = focus[2] - 0.0f;
}
