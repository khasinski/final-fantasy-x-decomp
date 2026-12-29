#include "camera_math.h"

/* Screen depth ramp dispatch (family F9, TU rank 370, file09206). */

void effect_camera_depth_step_table(EffectRamp *r, float *out);

void effect_camera_depth_step(EffectRamp *ramp, float *out)
{
    switch (ramp->type) {
    case 0:
        break;
    case 1:
        effect_camera_depth_step_table(ramp, out);
        break;
    }
}
