#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;

void shiva_summon_descent_y_step(void)
{
    MeshEffect09206 *w = D_01B0C888;
    w->poses[2].position.v.y = w->poses[1].position.v.y += 0.5f;
}

void shiva_summon_descent_y_reset(void)
{
    MeshEffect09206 *w = D_01B0C888;
    float v = w->restorePosition.v.y;
    w->poses[1].position.v.y = v;
    w->poses[2].position.v.y = v;
}
