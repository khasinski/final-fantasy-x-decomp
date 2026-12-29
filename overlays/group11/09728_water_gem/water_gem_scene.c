/* Effect 09728 (Flash Flood, Tidal Wave, Dark Rain, Water Gem): Scene task. It dims the map light to 0.3, reads how
 * many hits each target takes, and starts the hits one after another, at least 28 frames apart, on targets picked at
 * random by their remaining hits. The damage of each hit follows after 0.9 seconds. At the end the light comes back.
 * Also used by 09729 (underwater). */
#define DIRECTOR_TASK water_gem_scene_task
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 27
#define END_FRAMES 60
#include "shared/battle/damage/multi_hit_director.inc.c"
