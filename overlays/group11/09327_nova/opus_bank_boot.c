/* Effect 09327 (Nova, Armageddon): has no scene code of its own in C. The scene is an Opus program inside the
 * effect's OEF2 archive; this boot function resolves the archive, adds a second block of resource data to it and
 * gives the program to the Opus interpreter with room for 512 units. The other two files are the usual Opus runtime
 * for overlays: the per-frame calls and 64 particle slots that the program can use. */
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
