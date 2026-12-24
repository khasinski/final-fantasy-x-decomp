/* Shared 09662/09718 main controller (1156 B, 09662 @ 0x01B03F28). */
#include "../09726/multi_hit_burst.h"

#define SCENE_ROOT g_8c8
#define EFFECT_ROOT g_8e8
#define DIRECTOR_TASK heat_blaster_scene_task
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE heat_blaster_burst_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 22
#define END_FRAMES 40
#include "../../multi_hit_director.inc.c"
