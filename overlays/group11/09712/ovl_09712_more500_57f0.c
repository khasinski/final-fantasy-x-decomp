#include "scene_objects.h"

extern SceneSlot64 g_line_trail_pool[512];
extern int g_line_trail_next_index, g_line_trail_wrap_index;

void scene_slot64_pool_clear(void)
{
    int i;
    SceneSlot64 *p = g_line_trail_pool;
    for (i = 512; i != 0; i--, p++) {
        p->active = 0;
    }
    g_line_trail_next_index = 0;
    g_line_trail_wrap_index = 0;
}
