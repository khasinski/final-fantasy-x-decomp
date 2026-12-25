#include "p7_overlay.h"
#include "p8_math.h"

/* F3 TU rank 60. */

float effect_target_get_rot(int idx)
{
    return Ch_GetRot(effect_target_get_handle(idx));
}

float effect_target_get_yaw(int idx)
{
    return wrapped_angle(4.712389f - effect_target_get_rot(idx));
}
