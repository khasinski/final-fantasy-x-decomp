/* Effect 09466 (Nova): has no scene code of its own in C. The scene is an Opus program inside the effect's OEF2
 * archive; this boot function adds a second block of resource data to the archive and starts the program on the Opus
 * interpreter of the main program. The two runtime files next to it hold the calls for each frame and 64 particle
 * slots that the program can use. */
#include "shared/script/opus/runtime.h"

extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

OvlR6Obj *opu_init(int poolKind, void *entryPc, Oef2Hdr *effect, void *pool, int capacity, int unused, int effectKey);

void opus_ovl_init(OvlR6Obj *);
void op_oef2_set(Oef2Hdr *, void *);
extern u8 g_tex_data_oef2[];
#define SHARED_FN opus_ovl_boot_with_bank
#define SHARED_S1 g_work_mem
#define SHARED_S2 g_effect_oef2
#define SHARED_S3 g_tex_data_oef2
#define SHARED_S4 opus_ovl_init
#include "shared/script/opus/script_with_bank_start.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
