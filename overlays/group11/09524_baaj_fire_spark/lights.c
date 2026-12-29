/* 09524 camera/effect setup (268 B). */

#include "shared/math/vector_types.h"
#include "shared/light/light_manager.h"

extern LightMgr g_light_mgr;

void baaj_spark_multi_light_cb(void)
{
    Vec4 pitch_yaw;
    Vec4 color;
    float zero = 0.0f;
    LightFade *s;

    pitch_yaw.x = zero;
    pitch_yaw.y = -2.3911011f;
    effect_light_mgr_set_dir(&g_light_mgr, 1, &pitch_yaw.x, 1);

    pitch_yaw.x = zero;
    pitch_yaw.y = 1.7453293f;
    effect_light_mgr_set_dir(&g_light_mgr, 2, &pitch_yaw.x, 1);

    s = &g_light_mgr.color[1];
    s->cur[0] = 2.0f;
    s->cur[1] = 2.0f;
    s->cur[2] = 2.0f;
    s = &g_light_mgr.color[2];
    s->cur[0] = 2.0f;
    s->cur[1] = 2.0f;
    s->cur[2] = 2.0f;
    s = &g_light_mgr.color[3];
    s->cur[0] = zero;
    s->cur[1] = zero;
    s->cur[2] = zero;
    color.x = zero;
    color.y = zero;
    color.z = zero;
    effect_light_mgr_set_color(&g_light_mgr, 1, &color.x, 5);
    effect_light_mgr_set_color(&g_light_mgr, 2, &color.x, 5);
    effect_light_mgr_set_color(&g_light_mgr, 3, &color.x, 5);
}
