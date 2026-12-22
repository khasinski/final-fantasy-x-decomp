#include "particle_slot.h"

extern T6_PrOps *D_01B00918[];
extern HeapCfg *D_01B0A8A0[64];
extern HeapMgr D_01B0CBA0;

int opus_ovl_part_find_cfg(void *target);

void opus_ovl_part_init_slot(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0CBA0, opus_ovl_part_find_cfg, D_01B0A8A0, D_01B00918);
}
