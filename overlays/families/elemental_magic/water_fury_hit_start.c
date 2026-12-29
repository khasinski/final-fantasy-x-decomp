/* Effect 09458 (Watera Fury): starts one hit of the attack at one target, a particle and a sound at a slightly random
 * place, with another particle for flying targets. The scene task in families/fury/fury_tier_two_scene.c calls it once per hit;
 * the task of the hit in shared/battle/damage/waterfall_damage_half_second.c applies the damage after half a second and cleans up. Also used by
 * 09544 (Water Fury) and 09721 (Waterfall, Aqua Toxin). */
#define FURY_HIT_START_FUNC water_fury_ego_scene_init
#define FURY_HIT_FLYING_PARTICLE 1
#include "shared/battle/damage/fury_hit_start.inc.c"
