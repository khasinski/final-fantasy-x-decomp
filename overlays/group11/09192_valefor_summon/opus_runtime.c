/* Effect 09192: no battle command has this effect number, but the image is byte for byte the same as 09613, the
 * effect of a Summon command. The scene is an Opus program in the embedded OEF2 archive; this file starts it in the
 * overlay's own pool, runs it in three phases per frame and manages up to 64 particle parts for it. The shutdown in
 * group11/09192_valefor_summon/direction_restore.c turns the caster back to the battle direction. */
#define V6_RT0_VT50 D_01B00000
#define V6_RT0_PR_OPS D_01B006E8
#define V6_RT0_PART_PTRS g_part_pointers
#define V6_RT0_ERR_MEM D_01B0A648
#define V6_RT0_ERR_SLOT D_01B0A678
#define V6_RT0_CFGS D_01B0A690
#define V6_RT0_SAVED_CFGS D_01B0A790
#define V6_RT0_KEYS D_01B0A890
#define V6_RT0_SLOTS D_01B0A990
#define V6_RT0_HEAP D_01B0C990
#define V6_RT0_OEF2_HDR D_01B0D040
#define V6_RT0_OEF2_END D_01C09430

#define V6_RT0_FN_INIT opus_ovl_init
#define V6_RT0_FN_NOOP1 func_01B00A40
#define V6_RT0_FN_STEP opus_ovl_run_before
#define V6_RT0_FN_DRAW opus_ovl_run_after
#define V6_RT0_FN_NOOP2 func_01B00BF8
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
#define V6_RT0_FN_NOOP3 func_01B01280
#define V6_RT0_FN_FIND_CFG opus_ovl_part_find_cfg
#define V6_RT0_FN_BOOT opus_ovl_boot
#define V6_RT0_FN_INIT_SLOT opus_ovl_part_init_slot

#include "shared/script/opus/runtime.inc.c"
