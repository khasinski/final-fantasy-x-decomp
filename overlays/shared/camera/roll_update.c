#include "camera_math.h"

/* Ramp step dispatch (family F9, TU rank 260, file09206). */

void effect_camera_roll_step_lerp(EffectRamp *r, float *out);
void effect_camera_roll_step_table(EffectRamp *r, float *out);

void effect_camera_roll_step(EffectRamp *r, float *out)
{
    switch (r->type) {
    case 0:
        break;
    case 1:
        effect_camera_roll_step_lerp(r, out);
        break;
    case 2:
        effect_camera_roll_step_table(r, out);
        break;
    }
}
