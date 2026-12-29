/* Effect 09750 (Judgment Day): start of the effect. The scene is no C code but an Opus program in the effect's OEF2
 * archive, with 48 textures, four sounds and one particle file. This function joins the archive header with its
 * separate data block and hands the program to the Opus interpreter of the main program. opus_runtime.c
 * has the callbacks for each frame and for up to 64 particle parts. */
#include "shared/script/opus/runtime.h"

extern Oef2Hdr g_effect_oef2_data;
extern u8 g_opus_pool_mem[];

OpusPool *opu_init(int poolKind, void *entryPc, Oef2Hdr *effect, void *obj, int capacity, int unused, int effectKey);

void opus_ovl_init(OpusPool *);
void op_oef2_set(Oef2Hdr *, void *);
extern u8 g_effect_oef2_bank[];
#define SHARED_WORK_MEMORY g_opus_pool_mem
#define SHARED_EFFECT_OEF2 g_effect_oef2_data
#define SHARED_BANK_OEF2 g_effect_oef2_bank
#include "shared/script/opus/script_with_bank_start.inc.c"
#undef SHARED_WORK_MEMORY
#undef SHARED_EFFECT_OEF2
#undef SHARED_BANK_OEF2
