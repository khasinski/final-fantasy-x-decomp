#include "shared/three_pass_mesh_state.h"

extern MeshEffect09206 *g_scene_work;

void shiva_summon_descent_y_step(void)
{
    MeshEffect09206 *w = g_scene_work;
    w->poses[2].position.v.y = w->poses[1].position.v.y += 0.5f;
}

void shiva_summon_descent_y_reset(void)
{
    MeshEffect09206 *w = g_scene_work;
    float v = w->restorePosition.v.y;
    w->poses[1].position.v.y = v;
    w->poses[2].position.v.y = v;
}
