#include "vu0.h"
#include "scene.h"
#include "p8_api.h"

extern DiamondDustScene *g_scene_work;

static inline void copy_vec128(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void diamond_dust_pillar_reset_zoom_blur(void)
{
    DiamondDustScene *scene = g_scene_work;
    FadeActor *pillar = &scene->particles[3];
    ScreenProjection *blur;

    pillar->scale[3] = 0.13f;
    pillar->scale[2] = 0.13f;
    pillar->scale[1] = 0.13f;
    pillar->scale[0] = 0.13f;
    copy_vec128(pillar->position, scene->casterStartPos);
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
