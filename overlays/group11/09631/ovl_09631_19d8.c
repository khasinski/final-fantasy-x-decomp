#define SCENE D_01B0A1E0
#define MODEL D_01B0A1E4
#define GET_CHARACTER effect_target_get_handle
#define SET_RANGE effect_target_set_texture_base
#define GET_MATRICES effect_copy_screen_camera_mtx
#define INIT_RESOURCE shape_player_init
#define UPDATE_COLOR bahamut_summon_back_color_lerp_step
#define BUILD_MODEL bahamut_summon_build_mdc_model
#define DRAW_MODEL bahamut_summon_draw_fading_model
#define INIT_TRAIL model_trail_init
#define SCENE_TYPE CompactFadeScene
#include "draw_fading_model.inc.c"
