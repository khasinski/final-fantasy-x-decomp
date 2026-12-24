/* Effect 09662: scene task that throws the hits of the attack 23 frames or more apart; also used by 09718 (Heat
 * Blaster, Brimstone). The number of hits comes from the damage records of the targets, and each hit picks its target
 * at random, weighted by the hits still left for it. A helper of the container starts the burst of a hit, whose
 * damage follows a quarter of a second later. The battle map stays at half light until 40 frames after the last hit. */
#include "../09726/multi_hit_burst.h"

#define DIRECTOR_TASK heat_blaster_scene_task
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE heat_blaster_burst_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 22
#define END_FRAMES 40
#include "../../multi_hit_director.inc.c"
