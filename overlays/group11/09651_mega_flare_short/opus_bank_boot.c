/* Effect 09651 (Mega Flare): the start entry of the short version; 09214 is the full one. It links the effect archive
 * of the overlay with a second data block and hands the scene program stored in it to the resident Opus interpreter.
 * The archive holds one program, 25 textures, one vibration pattern, sounds and one particle set. The callbacks for
 * the particles are in the two runtime files next to this one. */
#include "shared/script/opus/runtime.h"

extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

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
