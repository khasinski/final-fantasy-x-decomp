/* Effect 09485 (Waterga Fury): scene task that strikes once for every hit of the command. It darkens the map, then
 * starts one water strike about every 28 frames at a target picked at random, weighted by the hits that target still
 * has to take. Each strike, set up in families/elemental_magic/water_gem_hit_start.c, is a particle with sound that applies the damage of its hit.
 * After the last one the caster plays its end motion and the light returns. */
#define DIRECTOR_TASK waterga_fury_scene_task
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE water_fury_ego_scene_init
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 27
#define END_FRAMES 60
#ifdef FFX_EFFECT_JP
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 114)
#else
#define LAST_HIT_MOTION MsEffectPlayEndMotion(g_effect_id)
#endif
#define WAIT_FOR_MOTION
#include "shared/battle/damage/multi_hit_director.inc.c"
