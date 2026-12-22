#include "particle_slot.h"

extern T6_PrOps *D_01B00210[];
extern HeapCfg *D_01B09BB0[64];
extern HeapMgr D_01B0BEB0;
extern Oef2Hdr D_01B0C520;
extern u8 D_01B0CBC0[];

extern void opus_ovl_init_debug_direct(void *);
extern int opus_ovl_part_find_cfg(void *);
extern OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

#define SHARED_FN opus_ovl_boot_debug_direct
#define SHARED_S1 D_01B0CBC0
#define SHARED_S2 D_01B0C520
#define SHARED_S3 opus_ovl_init_debug_direct
#include "shared/func_01B00E60_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void opus_ovl_part_init_slot(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0BEB0, opus_ovl_part_find_cfg, D_01B09BB0, D_01B00210);
}

void func_01B00FB0(void)
{
}
