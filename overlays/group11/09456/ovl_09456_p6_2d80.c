#define DIRECTOR_TASK ovl_09456_p6_2d80
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 20
#define END_FRAMES 40
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 106)
#define WAIT_FOR_MOTION
#include "../../multi_hit_director.inc.c"
