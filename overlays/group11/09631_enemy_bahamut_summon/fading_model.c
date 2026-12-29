#define SCENE g_scene_work
#define MODEL g_bahamut_mdc
#define GET_CHARACTER effect_target_get_handle
#define SET_RANGE effect_target_set_texture_base
#define GET_MATRICES effect_copy_screen_camera_mtx
#define INIT_RESOURCE shape_player_init
#define UPDATE_COLOR bahamut_summon_back_color_lerp_step
#define BUILD_MODEL bahamut_summon_build_mdc_model
#define DRAW_MODEL bahamut_summon_draw_fading_model
#define INIT_TRAIL model_trail_init
#define SCENE_TYPE DarkBahamutWork
#include "scene_work.h"
#include "group11/09212_bahamut_summon/fading_model_draw.inc.c"
