/* Effect 09456 (Thundara Fury): scene task that throws all hits of the attack one by one. The number of hits comes
 * from the damage records of the targets, and each hit picks its target at random, weighted by the hits that are
 * still left for it. A helper of the container starts the particle, the sound and the damage of a hit. The light of
 * the battle map is halved until the last hit. Also used by 09458 (Watera Fury) with another helper. */
#define DIRECTOR_TASK fury_tier_two_scene_task
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 20
#define END_FRAMES 40
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 106)
#define WAIT_FOR_MOTION
#include "shared/battle/damage/multi_hit_director.inc.c"
