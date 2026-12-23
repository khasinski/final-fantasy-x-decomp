#include "scene_objects.h"

extern SceneSlot64 D_01B10490[512];
extern int D_01B18490, D_01B18494;

void scene_slot64_pool_clear(void)
{
    int i;
    SceneSlot64 *p = D_01B10490;
    for (i = 512; i != 0; i--, p++) {
        p->active = 0;
    }
    D_01B18490 = 0;
    D_01B18494 = 0;
}
