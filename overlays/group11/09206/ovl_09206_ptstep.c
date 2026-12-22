#include "p9_overlay.h"

/* Screen depth ramp dispatch (family F9, TU rank 370, file09206). */

void func_01B0A7D0(EffectRamp *r, float *out);

void func_01B0A7A8(EffectRamp *r, float *out)
{
    switch (r->type) {
    case 0:
        break;
    case 1:
        func_01B0A7D0(r, out);
        break;
    }
}
