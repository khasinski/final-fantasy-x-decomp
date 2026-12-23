#include "three_pass_mesh_state.h"
#include "p1_overlay.h"

extern MeshEffect09630 *D_01B0C0B0;
extern void effect_task_free(void *);
extern void *effect_target_get_handle(int);

void shiva_summon_blend_draw_stop(void)
{
    MeshEffect09630 *s0 = D_01B0C0B0;
    void *h;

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
