#define BASIS_OFFSET 0xB90
#define POSITION_OFFSET 0xC80
#define DESTINATION_OFFSET 0xCC0
#define EFFECT_STATE D_01B0A480
#define APPLY_OFFSET vec3_add_rotated_offset
#define SET_EMITTER effect_color_flash_start
#define SET_TIMER effect_screen_blur_start
#define INIT_EMITTER yojimbo_summon_flash_blur_start
#include "emitter_init.inc.c"
