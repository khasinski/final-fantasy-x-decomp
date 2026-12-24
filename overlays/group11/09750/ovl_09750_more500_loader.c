#include "v6_runtime.h"

extern Oef2Hdr D_01B0CF30;
extern u8 D_01C2FCC0[];

OvlR6Obj *opu_init(int poolKind, void *entryPc, Oef2Hdr *effect, void *obj, int capacity, int unused, int effectKey);

void opus_ovl_init(OvlR6Obj *);
void op_oef2_set(Oef2Hdr *, void *);
extern u8 D_01B3EAE0[];
#define SHARED_FN opus_ovl_boot_with_bank
#define SHARED_S1 D_01C2FCC0
#define SHARED_S2 D_01B0CF30
#define SHARED_S3 D_01B3EAE0
#define SHARED_S4 opus_ovl_init
#include "shared/func_01B01498_09198.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
