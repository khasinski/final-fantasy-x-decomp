#include "three_pass_mesh_state.h"

extern MeshEffect09630 *g_scene_work;
extern void effect_task_free(void *);

void shiva_summon_crystal_draw_stop(void)
{
    MeshEffect09630 *s0 = g_scene_work;
    if (s0->meshTask != 0) {
        effect_task_free(s0->meshTask);
        s0->meshTask = 0;
    }
}
