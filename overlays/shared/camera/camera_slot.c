#include "camera_math.h"

/* Effect slot lookup (family F9, TU rank 344, file09206). */

extern int g_active_camera_index;
extern EffectCamera g_effect_cameras[];

EffectCamera *effect_camera_get_slot(int i)
{
    if (i == -1) {
        i = g_active_camera_index;
    }
    return &g_effect_cameras[i];
}
