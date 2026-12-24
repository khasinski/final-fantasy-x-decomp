#include "three_pass_mesh_state.h"
#include "p1_overlay.h"

extern MeshEffect09630 *g_scene_work;
extern void effect_task_free(void *);
extern void *effect_target_get_handle(int);

void shiva_summon_blend_draw_stop(void)
{
    MeshEffect09630 *work = g_scene_work;
    void *h;

    if (work->drawTask != 0) {
        effect_task_free(work->drawTask);
        work->drawTask = 0;
    }
    h = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
    h = effect_target_get_handle(1);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
}
