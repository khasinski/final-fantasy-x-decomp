/* Effect 09198 (Oblivion): Start of the effect. The scene itself is no C code but a script in the effect's resource
 * data (OEF2), which the opu script interpreter of the main program runs. This function links the resource header
 * with its separate data block and starts the interpreter on that script; opus_runtime.c adds the
 * callbacks for each frame and for the particle parts. */
#include "shared/script/opus/runtime.h"

extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

OpusPool *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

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
