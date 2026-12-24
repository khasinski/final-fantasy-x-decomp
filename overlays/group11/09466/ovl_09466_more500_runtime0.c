#define V6_RT0_VT50 g_opus_ovl_callbacks
#define V6_RT0_PART_PTRS g_part_pointers
#define V6_RT0_ERR_MEM g_msg_packet_mem_err
#define V6_RT0_ERR_SLOT g_msg_no_free_slot
#define V6_RT0_CFGS g_particle_cfgs
#define V6_RT0_SAVED_CFGS g_saved_particle_cfgs
#define V6_RT0_KEYS g_particle_slot_keys
#define V6_RT0_SLOTS g_particle_slots
#define V6_RT0_HEAP g_particle_heap_mgr

#define V6_RT0_FN_INIT opus_ovl_init
#define V6_RT0_FN_SHUTDOWN opus_ovl_shutdown
#define V6_RT0_FN_NOOP1 func_01B00B30
#define V6_RT0_FN_STEP opus_ovl_run_before
#define V6_RT0_FN_DRAW opus_ovl_run_after
#define V6_RT0_FN_NOOP2 func_01B00CE8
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
#define V6_RT0_FN_NOOP3 func_01B01370
#define V6_RT0_FN_FIND_CFG opus_ovl_part_find_cfg

#include "../../v6_runtime0.inc.c"
