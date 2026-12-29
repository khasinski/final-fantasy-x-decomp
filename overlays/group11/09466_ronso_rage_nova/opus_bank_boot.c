/* Effect 09466 (Nova): has no scene code of its own in C. The scene is an Opus program inside the effect's OEF2
 * archive; this boot function adds a second block of resource data to the archive and starts the program on the Opus
 * interpreter of the main program. The two runtime files next to it hold the calls for each frame and 64 particle
 * slots that the program can use. */
#include "shared/script/opus/runtime.h"

extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

OpusPool *opu_init(int poolKind, void *entryPc, Oef2Hdr *effect, void *pool, int capacity, int unused, int effectKey);

void opus_ovl_init(OpusPool *);
void op_oef2_set(Oef2Hdr *, void *);
extern u8 g_tex_data_oef2[];
#define SHARED_WORK_MEMORY g_work_mem
#define SHARED_EFFECT_OEF2 g_effect_oef2
#define SHARED_BANK_OEF2 g_tex_data_oef2
#include "shared/script/opus/script_with_bank_start.inc.c"
#undef SHARED_WORK_MEMORY
#undef SHARED_EFFECT_OEF2
#undef SHARED_BANK_OEF2
