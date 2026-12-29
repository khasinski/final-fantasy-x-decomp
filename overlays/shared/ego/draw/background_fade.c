/* Shared P6 -O0 helper: light fade setup (hash 753f2c, 224B). */
#include "shared/ego/effect_scheduler.h"
#include "shared/light/model_light_fade.h"
#include "shared/draw/vu0_overlay.h"

void EgoBgVal_start_fade(LightFadeSetup *arg)
{
    ModelLight *obj = arg->object;

    obj->rate = arg->rate;
    obj->progress = 0.0f;
    if (arg->mode != 0) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
        OVL_SUB_XYZW_2(obj->colorDelta, obj->color, obj->currentColor, obj->ambientDelta, obj->factors, obj->currentAmbient);
    }
}
