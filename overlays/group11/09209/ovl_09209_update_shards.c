#define UPDATE_SHARDS diamond_dust_shards_update_task
#define BEGIN_SHARDS effect_gs_setup_shards_fog
#define END_SHARDS effect_gs_restore_test_zbuf
#define DRAW_SHARD diamond_dust_draw_shard_3pass
#define SET_TIMER effect_apply_damage
#define GET_MATERIAL particle_mgr_get_shape_anim
#define INIT_MATERIAL shape_player_init
#define ALLOC_PARTICLE animated_particle_pool_alloc
#define SHARD_WORK D_01B0BD58
#define SHARD_RESOURCES D_01B123A0
#define PARTICLE_MATERIALS D_01B0BC30
#define SHARD_COUNTDOWN_OFFSET 0x62A4
#include "../../update_shards.inc.c"
