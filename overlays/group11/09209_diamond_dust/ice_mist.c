#include "shared/diamond_dust_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"

extern u8 g_particle_mgr[];
extern DiamondDustScene *g_scene_work;

void diamond_dust_ice_mist_start(void)
{
    FadeActor *it = &g_scene_work->particles[4];
    DiamondDustScene *s = g_scene_work;

    particle_mgr_start(g_particle_mgr, it, 4, 0.12f, 0, 0, 0);
    copy_vec(s->particles[4].position, s->focusPos);
    it->rotation[1] = s->casterYaw;
    it->offset[2] = 95.0f;
    it->position[1] -= 1.0f;
}
