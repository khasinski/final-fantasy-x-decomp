/* Effect 09722 (Firestorm, Burning Soul, Abaddon Flame, Fire Gem): Scene task. It dims the map light to 0.3, reads
 * how many hits each target takes, and starts the hits one after another, at least 29 frames apart, on targets picked
 * at random by their remaining hits. Each hit is a particle with sound that deals its damage after 0.7 seconds. At
 * the end the light comes back. Also used by 09723 (underwater). */
#define DIRECTOR_TASK fire_gem_scene_task
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 28
#define END_FRAMES 60
#include "shared/battle/damage/multi_hit_director.inc.c"
