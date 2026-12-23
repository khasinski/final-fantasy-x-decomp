#include "scene_objects.h"

extern SceneSlot64 D_01B10A70[512];
extern int D_01B18A70, D_01B18A74;

void scene_slot64_pool_clear(void)
{
    int i;
    SceneSlot64 *p = D_01B10A70;
    for (i = 512; i != 0; i--, p++) {
        p->active = 0;
    }
    D_01B18A70 = 0;
    D_01B18A74 = 0;
}
