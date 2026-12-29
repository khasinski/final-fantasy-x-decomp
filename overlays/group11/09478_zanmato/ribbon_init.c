#include "shared/particle/trail/ribbon.h"

void zanmato_ribbon_init(DelayedRibbon *trail)
{
    trail->ribbon.colors[0].packed = 0x80;
    trail->ribbon.colors[1].packed = 0x80800040;
    trail->ribbon.next = 0;
    trail->ribbon.count = 0;
    trail->fadeDelay = 0x96;
}
