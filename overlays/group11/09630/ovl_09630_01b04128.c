#include "three_pass_mesh_state.h"
#include "p1_overlay.h"

extern MeshEffect09630 *D_01B0C0B0;
extern void effect_task_free(void *);
extern void *func_01B04BF0(int);

void func_01B04128(void)
{
    MeshEffect09630 *s0 = D_01B0C0B0;
    void *h;

    if (s0->drawTask != 0) {
        effect_task_free(s0->drawTask);
        s0->drawTask = 0;
    }
    h = func_01B04BF0(-1);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
    h = func_01B04BF0(1);
    Ch_TextureSetImageBase(h, -1, -1);
    Ch_TextureSetClutBase(h, -1, -1);
}
