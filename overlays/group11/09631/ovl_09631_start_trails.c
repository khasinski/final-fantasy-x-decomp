#define START_TRAILS func_01B02300
#define WORK D_01B0A1E0
#define MANAGER D_01B0A0B8
#define START_EFFECT particle_mgr_start
#define APPLY_ROTATION effect_target_make_scale_rot_mtx
#define SET_SCALE effect_target_set_shade_color
#define RESOURCE particle_mgr_get_shape_anim
#define INIT_TRAIL func_01B01CA8
#define UPDATE_TRAILS func_01B02228
#define CREATE_TASK effect_task_alloc
#define QUEUE_TASK effect_task_enqueue
#define SCENE_TYPE CompactFadeScene
#include "start_trails.inc.c"
