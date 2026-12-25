#include "scene.h"
#include "p8_api.h"

extern u8 g_particle_mgr[];
extern DiamondDustScene *g_scene_work;


void diamond_dust_snap_spark_start(void)
{
    DiamondDustScene *s = g_scene_work;
    FadeActor *m = &s->particles[6];
    float ang;

    particle_mgr_start(g_particle_mgr, m, 6, 0.015f, 0, 0, 0);
    diamond_dust_get_hand_pos(m->position);
    m->rotation[0] = 0.7853982f;
    ang = s->casterYaw + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    m->rotation[1] = ang;
    m->position[1] -= 0.5f;
}
