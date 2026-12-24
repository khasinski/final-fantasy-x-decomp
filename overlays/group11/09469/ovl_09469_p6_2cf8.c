#define DIRECTOR_TASK ovl_09469_p6_2cf8
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE firaga_fury_hit_start
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 28
#define END_FRAMES 60
#define LAST_HIT_MOTION MsEffectPlayEndMotion(g_effect_id)
#define WAIT_FOR_MOTION
#include "../../multi_hit_director.inc.c"
