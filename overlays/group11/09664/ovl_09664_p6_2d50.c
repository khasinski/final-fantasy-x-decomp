/* Effect 09664: scene task that throws the hits of the attack at least 21 frames apart. The number of hits comes from
 * the damage records of the targets, and each hit picks its target at random, weighted by the hits still left for it.
 * A helper starts the particle and sound of a hit. The battle map stays at half light until 40 frames after the last
 * hit. Also used by 09665, 09720 (Thunderbolt, Electroshock) and 09721 (Waterfall, Aqua Toxin). */
#define DIRECTOR_TASK ego_multi_hit_director_task
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE ego_multi_hit_strike_start
#define LIGHT_LEVEL 0.5f
#define HIT_INTERVAL 20
#define END_FRAMES 40
#include "../../multi_hit_director.inc.c"
