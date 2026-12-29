#include "scene.h"

void EgoThCst_get_flag_2000(HolyPathQuery *a)
{
    a->result = a->emitter->paths.head->flags & 0x2000;
}
