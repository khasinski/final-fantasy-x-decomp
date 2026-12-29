#include "vu0.h"
#include "shared/diamond_dust_scene.h"

extern DiamondDustScene *g_scene_work;

void diamond_dust_pillar_rescale_target(void)
{
    DiamondDustScene *scene = g_scene_work;
    FadeActor *pillar = &scene->particles[3];

    pillar->scale[3] = 0.26f;
    pillar->scale[2] = 0.26f;
    pillar->scale[1] = 0.26f;
    pillar->scale[0] = 0.26f;
    MMI_COPY_VEC_A3(pillar->position, scene->focusPos);
    pillar->offset[2] = 140.0f;
    pillar->position[1] -= 15.0f;
}
