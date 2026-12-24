/* Heat Blaster, scene task (shared by 09662 and 09718). */
#include "../09726/multi_hit_burst.h"

#define DIRECTOR_TASK heat_blaster_scene_task
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE heat_blaster_burst_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 22
#define END_FRAMES 40
#include "../../multi_hit_director.inc.c"
