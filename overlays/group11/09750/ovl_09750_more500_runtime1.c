#include "particle_slot.h"

extern T6_PrOps *g_particle_prop_ops_tbl[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapMgr g_particle_heap_mgr;

int opus_ovl_part_find_cfg(void *target);

void opus_ovl_part_init_slot(V6HeapOwner *owner)
{
    INIT_PARTICLE_SLOT(owner, g_particle_heap_mgr, opus_ovl_part_find_cfg, g_particle_cfgs, g_particle_prop_ops_tbl);
}
