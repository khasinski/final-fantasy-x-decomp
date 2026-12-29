#include "shared/three_pass_mesh_state.h"
#include "shared/battle/effect_api.h"

extern MeshEffect09206 *g_scene_work;

void shiva_summon_crystal_draw_stop(void)
{
    MeshEffect09206 *w = g_scene_work;
    if (w->meshTask != 0) {
        effect_task_free(w->meshTask);
        w->meshTask = 0;
    }
}
