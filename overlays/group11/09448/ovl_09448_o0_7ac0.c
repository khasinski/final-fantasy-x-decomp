/* Shared P6 -O0 helper: light fade setup (hash 753f2c, 224B). */
#include "p6_overlay.h"
#include "model_light_fade.h"

void EgoBgVal_start_fade(LightFadeSetup *arg)
{
    ModelLight *obj = arg->object;

    obj->rate = arg->rate;
    obj->progress = 0.0f;
    if (arg->mode != 0) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
        __asm__ volatile (
            "lqc2 $vf31, 0x0(%1)\n\t"
            "lqc2 $vf30, 0x0(%2)\n\t"
            "vsub.xyzw $vf31, $vf31, $vf30\n\t"
            "sqc2 $vf31, 0x0(%0)\n\t"
            "lqc2 $vf31, 0x0(%4)\n\t"
            "lqc2 $vf30, 0x0(%5)\n\t"
            "vsub.xyzw $vf31, $vf31, $vf30\n\t"
            "sqc2 $vf31, 0x0(%3)\n\t"
            :
            : "r"(obj->colorDelta), "r"(obj->color), "r"(obj->currentColor),
              "r"(obj->ambientDelta), "r"(obj->factors), "r"(obj->currentAmbient)
            : "memory"
        );
    }
}
