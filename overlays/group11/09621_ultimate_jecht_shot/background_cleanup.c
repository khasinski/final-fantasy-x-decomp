#include "ego_bg_val_l.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

extern void yiSetFogColor(void *);

void EgoBgValL_cleanup(EgoBgValL **arg)
{
    EgoFloat4 one;
    EgoInt4 fog;
    EgoBgValL *light;

    ego_node_detach(&(*arg)->node);
    light = *arg;
    OVL_ONE_FTOI0(&one, &light->fog, &fog);
    yiSetBackColor(&light->mapColor.x);
    yiSetColorScale(&one);
    yiRenderDisable(4);
    yiRenderEnable(1);
    yiSetFogColor(&fog);
}
