#include "shared/particle/trail/ribbon.h"

void zanmato_short_ribbon_init(DelayedRibbon *trail)
{
    u32 color0 = 0x80;
    u32 color1 = 0x80800040;
    u32 delay = 0x1E;
    trail->ribbon.colors[0].packed = color0;
    trail->fadeDelay = delay;
    trail->ribbon.colors[1].packed = color1;
    trail->ribbon.count = 0;
    trail->ribbon.next = 0;
}
