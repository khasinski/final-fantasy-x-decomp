#include "ego_bg_val_l.h"
#include "shared/ego/node/attach.h"
#include "shared/draw/vu0_overlay.h"

/* Arguments of EgoBgValL_init, see ego_bg_val_l_init. */
typedef struct {
    EgoBgValL *light;
    EgoNode *parent;
} BgLightInit;

extern EgoClass g_ego_bg_val_l_class; /* EgoBgValL */
extern void yiGetBackColor(void *);
extern void yiGetFogColor(void *);
extern void yiSetColorScale(void *);
extern void yiRenderEnable(int);

void EgoBgValL_init(void *message)
{
    EgoInt4 fog;
    BgLightInit *arg = message;
    EgoBgValL *light = arg->light;

    EgoAttachNode(&light->node, arg->parent, &g_ego_bg_val_l_class);
    yiGetBackColor(&light->mapColor);
    yiGetFogColor(&fog);
    {
        EgoFloat4 *fogScale = &light->fogScale, *originalFog = &light->fog;
        EgoFloat4 *targetFogScale = &light->targetFogScale, *fogScaleDelta = &light->fogScaleDelta;
        EgoFloat4 *scale = &light->scale, *targetScale = &light->targetScale, *scaleDelta = &light->scaleDelta;

        OVL_LIGHT_INIT(&fog, originalFog, fogScaleDelta, scaleDelta, fogScale, targetFogScale, scale, targetScale);
        yiSetColorScale(scale);
    }
    yiRenderEnable(4);
    light->flags = 1;
    light->darkThreshold = 0.005f;
    light->progress = light->endThreshold = 1.0f;
}
