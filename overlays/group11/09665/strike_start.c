/* Effect 09665: starts one hit of an attack at one target: a particle and a sound at a slightly random place, on the
 * ground for a target that does not fly. The scene task in shared/battle/damage/elemental_hit_director.c calls it once per hit; the task
 * in shared/battle/damage/waterfall_damage_half_second.c applies the damage half a second later and cleans up. No battle command uses this effect;
 * the code is shared with Watera Fury (09458). */
#define FURY_HIT_START_FUNC water_fury_ego_scene_init
#define FURY_HIT_FLYING_PARTICLE 0
#include "shared/battle/damage/fury_hit_start.inc.c"
