#include "v6_runtime.h"

extern Oef2Hdr g_effect_oef2_data;
extern u8 g_opus_pool_mem[];

OvlR6Obj *opu_init(int poolKind, void *entryPc, Oef2Hdr *effect, void *obj, int capacity, int unused, int effectKey);

void opus_ovl_init(OvlR6Obj *);
void op_oef2_set(Oef2Hdr *, void *);
extern u8 g_effect_oef2_bank[];
#define SHARED_FN opus_ovl_boot_with_bank
#define SHARED_S1 g_opus_pool_mem
#define SHARED_S2 g_effect_oef2_data
#define SHARED_S3 g_effect_oef2_bank
#define SHARED_S4 opus_ovl_init
#include "shared/func_01B01498_09198.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
