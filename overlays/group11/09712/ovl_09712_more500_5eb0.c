#include "scene_objects.h"

extern SceneSlot80 D_01B18370[256];

void scene_slot80_pool_clear(void)
{
    int i;
    SceneSlot80 *p = D_01B18370;
    for (i = 256; i != 0; i--, p++) {
        p->animation = 0;
    }
}
