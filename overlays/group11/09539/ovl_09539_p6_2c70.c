#define DIRECTOR_TASK ovl_09539_p6_2c70
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define HIT_INTERVAL 17
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 106)
#define WAIT_FOR_MOTION
#include "../../multi_hit_director.inc.c"
