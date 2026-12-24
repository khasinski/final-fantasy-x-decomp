#include "scene_objects.h"

extern SceneSlot80 g_sprite_pool[256];

SceneSlot80 *scene_slot80_pool_alloc(void)
{
    int i;
    SceneSlot80 *p = g_sprite_pool;
    for (i = 256; i != 0; i--, p++) {
        if (p->animation == 0) {
            return p;
        }
    }
    return 0;
}
