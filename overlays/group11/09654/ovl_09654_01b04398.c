#include "../../ribbon.h"

void func_01B04398(DelayedRibbon *trail)
{
    /* DEBT(REG): Preserve the register carrying this initializer into the ribbon stores. */
    register u32 c0 __asm__("$2") = 0x80800040;
    /* DEBT(REG): Preserve the register carrying this initializer into the ribbon stores. */
    register u32 c80 __asm__("$5") = 0x80;
    /* DEBT(REG): Preserve the register carrying this initializer into the ribbon stores. */
    register u32 c1e __asm__("$3") = 0x1E;
    trail->ribbon.colors[0].packed = c80;
    trail->fadeDelay = c1e;
    trail->ribbon.colors[1].packed = c0;
    trail->ribbon.count = 0;
    trail->ribbon.next = 0;
}
