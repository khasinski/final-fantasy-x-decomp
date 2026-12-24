#define DIRECTOR_TASK ovl_09485_p6_2d78
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE water_fury_ego_scene_init
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 27
#define END_FRAMES 60
#define LAST_HIT_MOTION MsEffectPlayEndMotion(g_effect_id)
#define WAIT_FOR_MOTION
#include "../../multi_hit_director.inc.c"
