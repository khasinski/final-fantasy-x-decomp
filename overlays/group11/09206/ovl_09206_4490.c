#include "three_pass_mesh_state.h"

#include "ovl_resident.h"
extern MeshEffect09206 *D_01B0C888;

extern struct Chr *effect_target_get_handle(s32);
extern void effect_task_free(P8Task *);

void shiva_summon_blend_draw_stop(void)
{
    MeshEffect09206 *s0 = D_01B0C888;
    struct Chr *h;

    if (s0->drawTask != 0) {
        effect_task_free(s0->drawTask);
        s0->drawTask = 0;
    }
    h = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
    h = effect_target_get_handle(1);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
}
