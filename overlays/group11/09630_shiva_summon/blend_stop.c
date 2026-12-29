#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "shared/script/opus/lists_draw.h"

extern MeshEffect09630 *g_scene_work;
extern void effect_task_free(void *);
extern void *effect_target_get_handle(int);

void shiva_summon_blend_draw_stop(void)
{
    MeshEffect09630 *work = g_scene_work;
    void *chr;

    if (work->drawTask != 0) {
        effect_task_free(work->drawTask);
        work->drawTask = 0;
    }
    chr = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    chr = effect_target_get_handle(1);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}
