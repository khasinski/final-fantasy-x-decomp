#include "group11/09206_shiva_summon/three_pass_mesh_state.h"

extern MeshEffect09630 *g_scene_work;
extern void effect_task_free(void *);

void shiva_summon_crystal_draw_stop(void)
{
    MeshEffect09630 *work = g_scene_work;
    if (work->meshTask != 0) {
        effect_task_free(work->meshTask);
        work->meshTask = 0;
    }
}
