/* 09455: Fira Fury, scene task. The hits are the bursts of Heat Blaster. */
#include "../09726/multi_hit_burst.h"

#define DIRECTOR_TASK fira_fury_scene_task
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE heat_blaster_burst_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 22
#define END_FRAMES 40
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 0x6A)
#define WAIT_FOR_MOTION
#include "../../multi_hit_director.inc.c"
