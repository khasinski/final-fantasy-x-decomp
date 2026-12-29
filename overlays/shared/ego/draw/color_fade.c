#include "ffx/rc_vu0.h"
#include "shared/color/color_and_scalar_fade.h"

void ego_color_scalar_fade_start(ColorAndScalarFade *arg)
{
    ColorAndScalarTarget *target = arg->object;

    target->channels.colorRate = arg->colorRate;
    target->channels.scalarRate = arg->scalarRate;
    if (arg->mode != 0) {
        target->channels.flags |= 2;
    } else {
        float *colorDelta = target->channels.colorDelta;
        float *targetColor = target->channels.targetColor;
        float *currentColor = target->channels.currentColor;

        target->channels.flags &= ~2;
        RC_VEC4_SUB(colorDelta, targetColor, currentColor);
        target->channels.scalarDelta = target->channels.targetScalar - target->channels.currentScalar;
        target->channels.colorPhase = target->channels.scalarPhase = 0.0f;
    }
    target->channels.flags |= 1;
}
