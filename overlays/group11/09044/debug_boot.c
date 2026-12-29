/* Effect 09044: starts an Opus effect script; no battle command uses this effect. Its built-in resource holds one
 * script and no textures, models, sounds or particles. In debug mode it runs an effect read from test files instead.
 * Most of the other files in this directory are the command library that some 130 Opus effects share: shards, arcs,
 * ring waves, screen dome, dissolving models. */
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
