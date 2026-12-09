#include "vu0.h"
#include "../../color_and_scalar_fade.h"

void func_01B0A6C8(ColorAndScalarFade *arg)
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
        VU0_LQC2_INPUTS(31, p30, p20, p40);
        VU0_LQC2(30, 0x0, p20);
        VU0_OP("vsub.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0x0, p40);
        d = target->channels.targetScalar - target->channels.currentScalar;
        {
            /* DEBT(REG): Both fade accumulators are cleared from $f2. */
            register float z __asm__("$f2") = 0.0f;
            /* DEBT(ORDER): Keep the floating zero live through both accumulator stores. */
            __asm__("" : "+f"(z));
            target->channels.scalarPhase = z;
            target->channels.colorPhase = z;
        }
        target->channels.scalarDelta = d;
    }
    target->channels.flags |= 1;
}
