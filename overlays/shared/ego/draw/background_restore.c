/* Shared P6 -O0 helper: light fade cleanup (hash 56790d, 172B). */
#include "shared/ego/effect_scheduler.h"
#include "shared/light/model_light_fade.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
typedef struct {
    ModelLight *obj;
} EgoFadeArg;

extern void ego_bg_val_detach(void *);
extern void yiSetFogColor(int *);

void EgoBgVal_restore(register EgoFadeArg *msg)
{
    float one[4] __attribute__((aligned(16)));
    int amb[4] __attribute__((aligned(16)));

    ego_bg_val_detach(msg->obj);
    OVL_ONE_FTOI0(one, msg->obj->originalAmbient, amb);
    yiSetBackColor(msg->obj->originalColor);
    yiSetColorScale(one);
    yiRenderDisable(4);
    yiRenderEnable(1);
    yiSetFogColor(amb);
}
