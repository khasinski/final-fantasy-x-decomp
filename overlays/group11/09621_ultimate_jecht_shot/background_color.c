#include "ego_bg_val_l.h"
#include "shared/battle/resident_api.h"

/* Arguments of EgoBgValL_start_color_fade, see ego_bg_val_l_start_color_fade. */
typedef struct {
    EgoBgValL *light;
    EgoFloat4 *color;
    float rate;
    int restore;
} BgColorFade;

void EgoBgValL_start_color_fade(void *message)
{
    EgoFloat4 color;
    BgColorFade *arg = message;
    EgoBgValL *light = arg->light;

    if (!(light->flags & 8)) {
        color.x = light->mapColor.x * light->scale.x;
        color.y = light->mapColor.y * light->scale.y;
        color.z = light->mapColor.z * light->scale.z;
        color.w = light->mapColor.w * light->scale.w;
        sceVu0CopyVector(&light->originalColor, &color);
    } else {
        sceVu0AddVector(&color, &light->color, &light->colorDelta);
    }
    sceVu0CopyVector(&light->color, &color);

    if (arg->restore) {
        sceVu0SubVector(&light->colorDelta, &light->originalColor, &color);
        light->flags |= 0x10;
    } else {
        sceVu0SubVector(&light->colorDelta, arg->color, &color);
    }

    light->colorProgress = 0.0f;
    light->colorRate = arg->rate;
    light->flags |= 8;
}
