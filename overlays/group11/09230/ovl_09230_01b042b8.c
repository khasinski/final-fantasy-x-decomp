#include "common.h"

struct Chr;
extern void Ch_ModelSetAlpha(struct Chr *chr, s32 i, float v);

void func_01B042B8(u8 **a0)
{
    u8 *v0 = *a0;
    Ch_ModelSetAlpha(*(void **)(v0 + 0x1EC), (s32)(*(void **)(v0 + 0x1F8)), 1.0f);
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
}
