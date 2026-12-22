#include "p7_overlay.h"

/* F3 TU rank 60. */

float effect_target_get_rot(int idx)
{
    return Ch_GetRot(effect_target_get_handle(idx));
}

float effect_target_get_yaw(int idx)
{
    float d = 4.712389f - effect_target_get_rot(idx);

    if (d > 3.1415927f) {
        d -= 6.2831855f;
    } else if (d < -3.1415927f) {
        d += 6.2831855f;
    }
    return d;
}
