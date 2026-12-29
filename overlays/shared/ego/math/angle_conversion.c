#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 100: angle conversions (radians to 0x10000-per-turn units). Compiled with -O0. */

float ego_dir_rad_to_yaw(register float rad)
{
    return 4.712389f - rad;
}

int ego_rad_to_angle16(register float rad)
{
    return rad * 32768.0f / 3.1415927f;
}
