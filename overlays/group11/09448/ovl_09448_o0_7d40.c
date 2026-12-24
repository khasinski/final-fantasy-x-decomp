/* Shared P6 -O0 helper: light fade cleanup (hash 56790d, 172B). */
#include "p6_overlay.h"
#include "model_light_fade.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
typedef struct {
    ModelLight *obj;
} EgoFadeArg;

extern void ego_bg_val_detach(void *);
extern void yiSetFogColor(int *);

void EgoBgVal_restore(register EgoFadeArg *arg)
{
    float one[4] __attribute__((aligned(16)));
    int amb[4] __attribute__((aligned(16)));

    ego_bg_val_detach(arg->obj);
    OVL_ONE_FTOI0_OUT_SECOND(one, arg->obj->originalAmbient, amb);
    yiSetBackColor(arg->obj->originalColor);
    yiSetColorScale(one);
    yiRenderDisable(4);
    yiRenderEnable(1);
    yiSetFogColor(amb);
}
