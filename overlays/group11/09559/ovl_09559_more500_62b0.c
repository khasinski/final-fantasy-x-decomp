#include "scene.h"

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
