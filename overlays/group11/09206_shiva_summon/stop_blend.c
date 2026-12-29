#include "three_pass_mesh_state.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern MeshEffect09206 *g_scene_work;


void shiva_summon_blend_draw_stop(void)
{
    MeshEffect09206 *work = g_scene_work;
    struct Chr *h;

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
