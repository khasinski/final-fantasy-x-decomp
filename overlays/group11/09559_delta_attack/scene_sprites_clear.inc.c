#include "scene_objects.h"

extern SceneSlot80 g_sprite_pool[256];

void scene_slot80_pool_clear(void)
{
    int i;
    SceneSlot80 *p = g_sprite_pool;
    for (i = 256; i != 0; i--, p++) {
        p->animation = 0;
    }
}
