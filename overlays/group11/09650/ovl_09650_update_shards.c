#define UPDATE_SHARDS func_01B02A08
#define BEGIN_SHARDS func_01B00E80
#define END_SHARDS effect_gs_restore_test_zbuf
#define DRAW_SHARD func_01B010C0
#define SET_TIMER effect_apply_damage
#define GET_MATERIAL particle_mgr_get_shape_anim
#define INIT_MATERIAL shape_player_init
#define ALLOC_PARTICLE animated_particle_pool_alloc
#define SHARD_WORK D_01B0A478
#define SHARD_RESOURCES D_01B0FB90
#define PARTICLE_MATERIALS D_01B0A350
#define SHARD_COUNTDOWN_OFFSET 0x6284
#include "../../update_shards.inc.c"
