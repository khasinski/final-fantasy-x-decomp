/* Effect 09455 (Fira Fury): scene task that throws all hits of the attack one by one. The number of hits comes from
 * the damage records of the targets, and each hit picks its target at random, weighted by the hits that are still
 * left for it. Each hit is a burst with a random size, started by the helper in families/elemental_magic/heat_blaster_burst_start.c, which applies
 * its damage a quarter of a second later. The light of the battle map is halved until the last hit. */
/* 09455: Fira Fury, scene task. The hits are the bursts of Heat Blaster. */
#include "shared/particle/burst_work.h"

#define DIRECTOR_TASK fira_fury_scene_task
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE heat_blaster_burst_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 22
#define END_FRAMES 40
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 0x6A)
#define WAIT_FOR_MOTION
#include "shared/battle/damage/multi_hit_director.inc.c"
