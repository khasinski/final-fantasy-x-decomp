#include "three_pass_mesh_state.h"

extern MeshEffect09630 *D_01B0C0B0;
extern void effect_task_free(void *);

void shiva_summon_crystal_draw_stop(void)
{
    MeshEffect09630 *s0 = D_01B0C0B0;
    if (s0->meshTask != 0) {
        effect_task_free(s0->meshTask);
        s0->meshTask = 0;
    }
}
