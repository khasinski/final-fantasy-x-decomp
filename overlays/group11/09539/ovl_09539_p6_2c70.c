/* Effect 09539 (Thunder Fury): the scene task, run every frame by the Ego task queue. It counts the hits each target
 * takes and starts them one after the other, each time at a random target weighted by the hits it has left. With the
 * last hit the caster plays its end motion. ovl_09539_p6_29f0.c sets up each hit with its particles, sound and
 * damage. Also used by 09544 (Water Fury), with the hit setup of 09458. */
#define DIRECTOR_TASK ovl_09539_p6_2c70
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define HIT_INTERVAL 17
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 106)
#define WAIT_FOR_MOTION
#include "../../multi_hit_director.inc.c"
