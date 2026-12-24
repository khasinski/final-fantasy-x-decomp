#include "../../ribbon.h"

void zanmato_short_ribbon_init(DelayedRibbon *trail)
{
    u32 c80 = 0x80;
    u32 color1 = 0x80800040;
    u32 c1e = 0x1E;
    trail->ribbon.colors[0].packed = c80;
    trail->fadeDelay = c1e;
    trail->ribbon.colors[1].packed = color1;
    trail->ribbon.count = 0;
    trail->ribbon.next = 0;
}
