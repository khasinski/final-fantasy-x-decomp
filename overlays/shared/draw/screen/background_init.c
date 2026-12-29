/* Shared P6 -O0 helper: light fade init (hash dbac5b, 312B). */
#include "shared/ego/effect_scheduler.h"
#include "shared/light/model_light_fade.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
extern void EgoNode_attach(void *);
extern void yiGetBackColor(int *);
extern void yiGetFogColor(int *);

void EgoBgVal_init_base(register ModelLightInit *arg)
{
    ModelLight *obj = arg->object;
    int amb[4] __attribute__((aligned(16)));

    EgoNode_attach(arg);
    yiGetBackColor(obj->originalColor);
    yiGetFogColor(amb);
    OVL_LIGHT_INIT_ONE_FIRST(amb, obj->originalAmbient, obj->ambientDelta, obj->colorDelta, obj->currentAmbient, obj->factors, obj->currentColor, obj->color);
    yiSetColorScale(obj->currentColor);
    yiRenderEnable(4);
    obj->flags = 1;
    obj->endThreshold = 1.0f;
    obj->darkThreshold = 0.005f;
    obj->progress = 1.0f;
}
