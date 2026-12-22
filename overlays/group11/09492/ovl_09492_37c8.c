#include "scene.h"

extern void effect_target_set_visible(int, int);

void func_01B037C8(int visible)
{
    int i;

    for (i = 0; i < D_01B00678.count; i++) {
        effect_target_set_visible(i, visible);
    }
}
