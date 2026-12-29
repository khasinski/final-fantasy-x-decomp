#include "scene.h"

void EgoThCst_path_pulled(HolyPathQuery *a)
{
    a->result = a->emitter->paths.head->flags & 0x2000;
}
