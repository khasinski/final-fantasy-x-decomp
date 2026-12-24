#include "multi_hit_burst.h"

#define DIRECTOR_TASK ovl_09726_p6_41f8
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE rolling_thunder_burst_start
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 28
#define END_FRAMES 60
#include "../../multi_hit_director.inc.c"
