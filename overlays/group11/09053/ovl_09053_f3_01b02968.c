#include "p7_overlay.h"

/* F3 TU rank 88. */

void func_01B02968(int idx, float r, float g, float b, int a1)
{
    Ch_SetShadeCol(effect_target_get_handle(idx), r, g, b, a1);
}
