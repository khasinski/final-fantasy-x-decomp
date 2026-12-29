/* Effect 09335: no battle command uses it. It is an Opus effect: this boot function gives the program inside the
 * effect's OEF2 archive to the Opus interpreter, and the scene itself is that program, not C code. The other files of
 * the directory are the runtime with 64 particle slots and this container's own versions of drawing commands for the
 * program: ring waves, arcs, and models with a light band, a reflection or dissolving triangles. */
#include "shared/script/opus/runtime.h"

extern T6_PrOps *g_particle_prop_ops_tbl[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapMgr g_particle_heap_mgr;
extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

extern void opus_ovl_init_debug_direct(void *);
extern int opus_ovl_part_find_cfg(void *);
extern OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

#define SHARED_FN opus_ovl_boot_debug_direct
#define SHARED_S1 g_work_mem
#define SHARED_S2 g_effect_oef2
#define SHARED_S3 opus_ovl_init_debug_direct
#include "shared/script/opus/debug_script_start.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#include "shared/script/opus/particle_slot_init.inc.c"

void opus_ovl_callback64_stub(void)
{
}
