#define START_TRAILS func_01B02510
#define WORK D_01B0A8E8
#define MANAGER D_01B0A7A0
#define START_EFFECT particle_mgr_start
#define APPLY_ROTATION effect_target_make_scale_rot_mtx
#define SET_SCALE effect_target_set_shade_color
#define RESOURCE particle_mgr_get_shape_anim
#define INIT_TRAIL func_01B01DC8
#define UPDATE_TRAILS func_01B02438
#define CREATE_TASK effect_task_alloc
#define QUEUE_TASK effect_task_enqueue
#define SCENE_TYPE FadeScene
#include "start_trails.inc.c"
