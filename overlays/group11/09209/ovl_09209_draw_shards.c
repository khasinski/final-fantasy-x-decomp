#define DRAW_SHARD diamond_dust_draw_shard_3pass
#define GET_PROJECTION_MATRICES effect_copy_screen_camera_mtx
#define GET_FOG_VECTORS effect_get_fog_params
#define PROJECT_VERTICES vu0_project_points_s16
#include "../../draw_shards_three_pass.inc.c"
