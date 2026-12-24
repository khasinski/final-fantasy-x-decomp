/* Shared 09427-cluster active slot setter/getter (68 B, 2 funcs). */

#include "effect_camera.h"

extern int g_active_camera_index;
extern EffectCamera g_effect_cameras[];

int effect_camera_set_active(int idx)
{
    int prev = g_active_camera_index;
    g_active_camera_index = idx;
    g_effect_cameras[prev].active = 0;
    g_effect_cameras[idx].active = 1;
    return prev;
}

int effect_camera_get_active(void)
{
    return g_active_camera_index;
}
