/* Effect 09754: no battle command uses it. The scene is no C code but an Opus program in the embedded OEF2 archive,
 * with 13 textures, one particle file and no sound. The boot function here hands the program to the Opus interpreter
 * of the main program; the other functions run it each frame and manage up to 64 particle parts for it. The init in
 * opus_init.c differs from the usual one: it does not clear video memory first. */
#define V6_RT0_PR_OPS g_particle_prop_ops
#define V6_RT0_PART_PTRS g_part_pointers
#define V6_RT0_ERR_MEM g_packet_overflow_text
#define V6_RT0_ERR_SLOT g_no_free_slot_text
#define V6_RT0_CFGS g_particle_cfgs
#define V6_RT0_SAVED_CFGS g_saved_particle_cfgs
#define V6_RT0_KEYS g_particle_slot_keys
#define V6_RT0_SLOTS g_particle_slots
#define V6_RT0_HEAP g_particle_heap_mgr
#define V6_RT0_OEF2_HDR g_effect_oef2_data
#define V6_RT0_OEF2_END g_opus_pool_mem

#define V6_RT0_FN_INIT_DECL opus_ovl_init_no_vram_clear
#define V6_RT0_FN_SHUTDOWN opus_ovl_shutdown
#define V6_RT0_FN_NOOP1 func_01B009B0
#define V6_RT0_FN_STEP opus_ovl_run_before
#define V6_RT0_FN_DRAW opus_ovl_run_after
#define V6_RT0_FN_NOOP2 func_01B00B68
#define V6_RT0_FN_POST opus_ovl_run_post
#define V6_RT0_FN_START opus_ovl_part_start
#define V6_RT0_FN_RUN opus_ovl_part_run
#define V6_RT0_FN_PUSH opus_ovl_part_push_cfgs
#define V6_RT0_FN_POP opus_ovl_part_pop_cfgs
#define V6_RT0_FN_RESET opus_ovl_part_reset_all
#define V6_RT0_FN_STOP opus_ovl_part_free
#define V6_RT0_FN_UNLOAD opus_ovl_part_unload_oef2
#define V6_RT0_FN_INIT_HEAP opus_ovl_part_init_heap
#define V6_RT0_FN_BIND opus_ovl_part_bind_data
#define V6_RT0_FN_NOOP3 func_01B011F0
#define V6_RT0_FN_FIND_CFG opus_ovl_part_find_cfg
#define V6_RT0_FN_BOOT opus_ovl_boot
#define V6_RT0_FN_INIT_SLOT opus_ovl_part_init_slot

#include "shared/script/opus/runtime.inc.c"
