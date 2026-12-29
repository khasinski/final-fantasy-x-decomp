#include "group11/09206_shiva_summon/three_pass_mesh_state.h"

extern MeshEffect09630 *g_scene_work;

void dark_shiva_summon_descent_y_step(void)
{
    MeshEffect09630 *p = g_scene_work;
    float f = p->poses[0].position.v.y + 0.5f;
    p->poses[0].position.v.y = f;
    p->poses[1].position.v.y = f;
}
