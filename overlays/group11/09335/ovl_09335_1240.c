#include "particle_slot.h"

extern T6_PrOps *D_01B005F8[];
extern HeapCfg *D_01B085D0[64];
extern HeapMgr D_01B0A8D0;
extern Oef2Hdr D_01B0AE90;
extern u8 D_01BB0930[];

extern void func_01B00818(void *);
extern int func_01B011C0(void *);
extern OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

#define SHARED_FN func_01B01240
#define SHARED_S1 D_01BB0930
#define SHARED_S2 D_01B0AE90
#define SHARED_S3 func_01B00818
#include "shared/func_01B00E60_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void func_01B012F8(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0A8D0, func_01B011C0, D_01B085D0, D_01B005F8);
}

void func_01B01390(void)
{
}
