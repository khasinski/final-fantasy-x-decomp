#include "group11/09209_diamond_dust/diamond_dust_scene_work.h"

#define UPDATE_SHARDS diamond_dust_shards_update_task
#define BEGIN_SHARDS effect_gs_setup_shards_fog
#define END_SHARDS effect_gs_restore_test_zbuf
#define DRAW_SHARD diamond_dust_draw_shard_3pass
#define SET_TIMER effect_apply_damage
#define GET_MATERIAL particle_mgr_get_shape_anim
#define INIT_MATERIAL shape_player_init
#define ALLOC_PARTICLE animated_particle_pool_alloc
#define SHARD_WORK g_scene_work
#define SHARD_RESOURCES g_effect_oef2_data
#define PARTICLE_MATERIALS g_particle_mgr
#define SHARD_WORK_TYPE DiamondDustWork
#include "group11/09209_diamond_dust/shards_update.inc.c"
