#include "scene_objects.h"

extern SceneSlot80 D_01B18BA0[256];

SceneSlot80 *scene_slot80_pool_alloc(void)
{
    int i;
    SceneSlot80 *p = D_01B18BA0;
    for (i = 256; i != 0; i--, p++) {
        if (p->animation == 0) {
            return p;
        }
    }
    return 0;
}
