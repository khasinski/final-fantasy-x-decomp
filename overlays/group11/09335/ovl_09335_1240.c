#include "particle_slot.h"

extern T6_PrOps *g_particle_prop_ops_tbl[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapMgr g_particle_heap_mgr;
extern Oef2Hdr D_01B0AE90;
extern u8 D_01BB0930[];

extern void opus_ovl_init_debug_direct(void *);
extern int opus_ovl_part_find_cfg(void *);
extern OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

#define SHARED_FN opus_ovl_boot_debug_direct
#define SHARED_S1 D_01BB0930
#define SHARED_S2 D_01B0AE90
#define SHARED_S3 opus_ovl_init_debug_direct
#include "shared/func_01B00E60_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void opus_ovl_part_init_slot(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, g_particle_heap_mgr, opus_ovl_part_find_cfg, g_particle_cfgs, g_particle_prop_ops_tbl);
}

void opus_ovl_callback64_stub(void)
{
}
