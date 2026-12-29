#define START_TRAILS bahamut_summon_start_wing_trails
#define WORK g_scene_work
#define MANAGER g_particle_mgr
#define START_EFFECT particle_mgr_start
#define APPLY_ROTATION effect_target_make_scale_rot_mtx
#define SET_SCALE effect_target_set_shade_color
#define RESOURCE particle_mgr_get_shape_anim
#define INIT_TRAIL model_trail_init
#define UPDATE_TRAILS bahamut_summon_wing_trails_task
#define CREATE_TASK effect_task_alloc
#define QUEUE_TASK effect_task_enqueue
#define SCENE_TYPE DarkBahamutWork
#include "scene_work.h"
#include "group11/09212_bahamut_summon/trails_start.inc.c"
