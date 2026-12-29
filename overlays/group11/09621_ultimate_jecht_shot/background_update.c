#include "ego_bg_val_l.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/short_visit.h"
#include "shared/draw/vu0_overlay.h"

extern void yiSetFogColor(void *);
extern void EgoBgValL_cleanup(void *);

static __inline__ void ego_bg_val_l_cleanup(EgoBgValL *light)
{
    EgoBgValL *m = light;
    EgoBgValL_cleanup(&m);
}

void EgoBgValL_visit(EgoShortVisit *visit)
{
    EgoInt4 color;

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        EgoBgValL *light = (EgoBgValL *)visit->cur;

        if (light->flags & 1) {
            OVL_APPROACH_2(&light->scale, &light->targetScale, &light->rate, &light->fogScale, &light->targetFogScale);
        } else {
            light->progress += light->rate;
            if (light->progress >= 1.0f) {
                EgoFloat4 *scale = &light->scale, *targetScale = &light->targetScale;
                EgoFloat4 *fogScale = &light->fogScale, *targetFogScale = &light->targetFogScale;

                light->progress = 1.0f;
                OVL_COPY_2(scale, targetScale, fogScale, targetFogScale);
            } else {
                OVL_STEP_2(&light->scale, &light->scaleDelta, &light->rate, &light->fogScale, &light->fogScaleDelta);
            }
        }

        yiSetColorScale(&light->scale);
        color.x = light->mapColor.x * light->scale.x;
        color.y = light->mapColor.y * light->scale.y;
        color.z = light->mapColor.z * light->scale.z;
        color.w = light->mapColor.w * light->scale.w;
        yiSetBackColor(&color.x);
        OVL_MUL_FTOI0(&color, &light->fogScale, &light->fog);
        yiSetFogColor(&color);

        if (light->flags & 8) {
            float progress = light->colorProgress + light->colorRate;

            if (progress >= 1.0f) {
                progress = 1.0f;
                if (light->flags & 0x10) {
                    light->flags &= ~8;
                }
            }
            light->colorProgress = progress;
            color.x = light->color.x + light->colorDelta.x * progress;
            color.y = light->color.y + light->colorDelta.y * progress;
            color.z = light->color.z + light->colorDelta.z * progress;
            color.w = light->color.w + light->colorDelta.w * progress;
            yiSetBackColor(&color.x);
        }

        /* The map is not drawn while it is dark. */
        if (light->flags & 2) {
            if (light->scale.x < light->darkThreshold && light->scale.y < light->darkThreshold &&
                light->scale.z < light->darkThreshold) {
                yiRenderDisable(1);
                light->flags &= ~2;
            }
        } else {
            if (light->scale.x >= light->darkThreshold && light->scale.y >= light->darkThreshold &&
                light->scale.z >= light->darkThreshold) {
                yiRenderEnable(1);
                light->flags |= 2;
            }
        }

        if ((light->flags & 4) && light->progress >= light->endThreshold) {
            ego_bg_val_l_cleanup(light);
        }
    }
}
