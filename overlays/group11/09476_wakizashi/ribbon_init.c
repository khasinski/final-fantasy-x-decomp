#include "shared/particle/trail/ribbon.h"

void wakizashi_ribbon_init(Ribbon *obj)
{
    obj->colors[0].packed = 0x00808000;
    obj->colors[1].packed = 0x80808060;
    obj->next = 0;
    obj->count = 0;
}
