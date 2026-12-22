#include "particle_slot.h"

extern T6_PrOps *D_01B00788[];
extern HeapCfg *D_01B0A710[64];
extern HeapMgr D_01B0CA10;

int opus_ovl_part_find_cfg(void *target);

void opus_ovl_part_init_slot(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0CA10, opus_ovl_part_find_cfg, D_01B0A710, D_01B00788);
}
