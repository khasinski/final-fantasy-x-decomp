#define V6_RT0_PR_OPS D_01B00620
#define V6_RT0_PART_PTRS g_part_pointers
#define V6_RT0_ERR_MEM D_01B0A538
#define V6_RT0_ERR_SLOT D_01B0A568
#define V6_RT0_CFGS g_particle_cfgs
#define V6_RT0_SAVED_CFGS D_01B0A680
#define V6_RT0_KEYS g_particle_slot_keys
#define V6_RT0_SLOTS g_particle_slots
#define V6_RT0_HEAP g_particle_heap_mgr
#define V6_RT0_OEF2_HDR D_01B0CF30
#define V6_RT0_OEF2_END D_01B54D10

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

#include "../../v6_runtime0.inc.c"
