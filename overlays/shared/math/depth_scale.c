#include "shared/camera/camera_math.h"

/* 1024 / resident scale (family F9, TU rank 280, file09206). */

float MsCameraGetScrDpt(void);

float effect_camera_get_depth_scale(void)
{
    return 1024.0f / MsCameraGetScrDpt();
}
