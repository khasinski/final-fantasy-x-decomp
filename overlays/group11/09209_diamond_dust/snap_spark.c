#include "shared/diamond_dust_scene.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"

extern u8 g_particle_mgr[];
extern DiamondDustScene *g_scene_work;


void diamond_dust_snap_spark_start(void)
{
    DiamondDustScene *s = g_scene_work;
    FadeActor *m = &s->particles[6];

    particle_mgr_start(g_particle_mgr, m, 6, 0.015f, 0, 0, 0);
    diamond_dust_get_hand_pos(m->position);
    m->rotation[0] = 0.7853982f;
    m->rotation[1] = wrapped_angle(s->casterYaw + 0.7853982f);
    m->position[1] -= 0.5f;
}
