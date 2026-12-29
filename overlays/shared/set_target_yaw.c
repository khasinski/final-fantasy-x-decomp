#include "effect_targets.h"
#include "shared/math/effect_interpolation.h"

/* F3 TU rank 36, first function. The second one (func_01B017E8) is a switch with a .rodata
 * jump table, which verify_overlays.py cannot relocate (it links .text only). */

void effect_target_set_yaw(int idx, float dir)
{
    effect_target_set_rot(idx, wrapped_angle(4.712389f - dir));
}
