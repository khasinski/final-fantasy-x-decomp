/* Effect 09726 (Rolling Thunder, Lightning Bolt, Thunderblast, Lightning Gem): Scene task. It dims the map light to
 * 0.3, reads how many hits each target takes, and starts the hits one after another, at least 29 frames apart, on
 * targets picked at random by their remaining hits. Each hit shows a first particle and after 1 second a second one
 * together with the damage. At the end the light comes back. Also used by 09727 (underwater). */
#include "shared/particle/burst_work.h"

#define DIRECTOR_TASK lightning_gem_scene_task
#define STRIKE_TYPE MultiHitBurst
#define START_STRIKE rolling_thunder_burst_start
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 28
#define END_FRAMES 60
#include "shared/battle/damage/multi_hit_director.inc.c"
