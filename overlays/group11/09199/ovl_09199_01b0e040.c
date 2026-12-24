#include "scene.h"
#include "ovl_resident.h"

void EgoTgts_get_center(IxionGroupCenter *a)
{
    u8 pad[0x30];
    (void)pad;
    sceVu0CopyVector(a->dst, &a->group->center.v);
}
