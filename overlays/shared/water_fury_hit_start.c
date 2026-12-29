/* Effect 09458 (Watera Fury): starts one hit of the attack at one target, a particle and a sound at a slightly random
 * place, with another particle for flying targets. The scene task in shared/fury_tier_two_scene.c calls it once per hit;
 * the task of the hit in shared/waterfall_strike.c applies the damage after half a second and cleans up. Also used by
 * 09544 (Water Fury) and 09721 (Waterfall, Aqua Toxin). */
#define OVL_9458_FUNC water_fury_ego_scene_init
#define OVL_9458_M5 1
#include "fury_strike_start.inc.c"
