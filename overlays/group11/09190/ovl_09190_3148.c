#include "scene.h"

void EgoThCst_get_flag_2000(HolyPathQuery *a)
{
    a->result = a->emitter->pathState.path->flags & 0x2000;
}
