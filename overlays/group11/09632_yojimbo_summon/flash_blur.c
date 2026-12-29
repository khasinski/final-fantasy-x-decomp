#define BASIS_OFFSET 0xB10
#define POSITION_OFFSET 0xBE0
#define DESTINATION_OFFSET 0xC00
#define EFFECT_STATE g_scene_work
#define APPLY_OFFSET vec3_add_rotated_offset
#define SET_EMITTER effect_color_flash_start
#define SET_TIMER effect_screen_blur_start
#define INIT_EMITTER yojimbo_summon_flash_blur_start
#include "group11/09474_yojimbo_summon/emitter_init.inc.c"
