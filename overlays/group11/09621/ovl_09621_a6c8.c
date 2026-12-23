#include "ffx/rc_vu0.h"
#include "../../color_and_scalar_fade.h"

void ego_color_scalar_fade_start(ColorAndScalarFade *arg)
{
    ColorAndScalarTarget *target = arg->object;
    target->channels.colorRate = arg->colorRate;
    target->channels.scalarRate = arg->scalarRate;
    if (arg->mode != 0) {
        target->channels.flags |= 2;
    } else {
        float *p40 = target->channels.colorDelta;
        float *p30 = target->channels.targetColor;
        float *p20 = target->channels.currentColor;
        float d;
        target->channels.flags &= ~2U;
        RC_VEC4_SUB(p40, p30, p20);
        d = target->channels.targetScalar - target->channels.currentScalar;
        {
            float z = 0.0f;
            target->channels.scalarPhase = z;
            target->channels.colorPhase = z;
        }
        target->channels.scalarDelta = d;
    }
    target->channels.flags |= 1;
}
