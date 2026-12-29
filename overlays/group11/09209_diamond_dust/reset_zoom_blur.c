#include "shared/math/vector_ops.h"
#include "shared/diamond_dust_scene.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;

void diamond_dust_pillar_reset_zoom_blur(void)
{
    DiamondDustScene *scene = g_scene_work;
    FadeActor *pillar = &scene->particles[3];
    ScreenProjection *blur;

    pillar->scale[3] = 0.13f;
    pillar->scale[2] = 0.13f;
    pillar->scale[1] = 0.13f;
    pillar->scale[0] = 0.13f;
    copy_vec(pillar->position, scene->casterStartPos);
    pillar->position[1] -= 15.0f;
    pillar->offset[2] = -5.0f;

    blur = &scene->zoomBlurs[1];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x30;
    blur->mode = 4;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[0] = 0.03f;
    blur->params[1] = 0.03f;
    blur->params[2] = 0.03f;
    effect_zoom_blur_start(blur, 0x75);
}
