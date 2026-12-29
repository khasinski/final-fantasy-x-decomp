/* Effect 09214 (Mega Flare): the start entry of the overlay. It relocates the effect's resource file with the
 * overlay's own data, then hands the scene program stored in it to the resident Opus interpreter (pool 1, capacity
 * 0x200). The callbacks for the particles of that program are in the two runtime files next to this one. */
#include "shared/script/opus/runtime.h"

extern Oef2Hdr D_01B0D960;
extern u8 D_01C39C50[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void opus_ovl_init(OvlR6Obj *);
void op_oef2_set(Oef2Hdr *, void *);
extern u8 D_01B78F10[];
#define SHARED_FN opus_ovl_boot_with_bank
#define SHARED_S1 D_01C39C50
#define SHARED_S2 D_01B0D960
#define SHARED_S3 D_01B78F10
#define SHARED_S4 opus_ovl_init
#include "shared/script/opus/script_with_bank_start.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
