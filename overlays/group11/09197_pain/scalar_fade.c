#include "shared/color/color_and_scalar_fade.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

void ego_color_scalar_fade_start(ColorAndScalarFade *a)
{
    ColorAndScalarTarget *o = a->object;

    o->channels.colorRate = a->colorRate;
    o->channels.scalarRate = a->scalarRate;
    if (a->mode != 0) {
        o->channels.flags = 1;
        return;
    }

    o->channels.flags = 0;
    {
        float *v40 = o->channels.colorDelta;
        float *v30 = o->channels.targetColor;
        float *v20 = o->channels.currentColor;
        OVL_SUB_XYZW_DST_SECOND(v40, v30, v20);
    }

    o->channels.colorPhase = o->channels.scalarPhase = 0.0f;
    o->channels.scalarDelta = o->channels.targetScalar - o->channels.currentScalar;
}
