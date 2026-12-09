#include "../../ribbon.h"

void func_01B06150(DelayedRibbon *trail)
{
    /* DEBT(REG): Preserve the register carrying this initializer into the ribbon stores. */
    register u32 v0 __asm__("$2") = 0x80800040;
    /* DEBT(REG): Preserve the register carrying this initializer into the ribbon stores. */
    register int a1 __asm__("$5") = 0x80;
    /* DEBT(ORDER): Keep the packed initializer values live before their stores. */
    __asm__("" : "+r"(v0), "+r"(a1));
    {
        /* DEBT(REG): Preserve the register carrying this initializer into the ribbon stores. */
        register int v1 __asm__("$3") = 0x96;
        /* DEBT(ORDER): Keep the packed initializer values live before their stores. */
        __asm__("" : "+r"(v1));
        trail->ribbon.colors[0].packed = a1;
        /* DEBT(ORDER): Preserve the order of the adjacent initialization stores. */
        __asm__ volatile("");
        trail->fadeDelay = v1;
        trail->ribbon.colors[1].packed = v0;
        trail->ribbon.next = 0;
        /* DEBT(ORDER): Preserve the order of the adjacent initialization stores. */
        __asm__ volatile("");
        trail->ribbon.count = 0;
    }
}
