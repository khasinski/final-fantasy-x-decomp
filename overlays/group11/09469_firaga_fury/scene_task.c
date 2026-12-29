/* Effect 09469 (Firaga Fury): the task that drives the scene. It darkens the map, counts how many hits each target
 * gets and starts them one after the other; each time it chooses a target at random, weighted by the hits still open.
 * families/elemental_magic/fire_gem_strike_start.c starts the particles and sound of a hit with a random size, and
 * families/elemental_magic/fire_gem_strike.c applies the damage 0.7 seconds later. */
#define DIRECTOR_TASK firaga_fury_scene_task
#define STRIKE_TYPE MultiHitStrike
#define START_STRIKE firaga_fury_hit_start
#define LIGHT_LEVEL 0.3f
#define HIT_INTERVAL 28
#define END_FRAMES 60
#ifdef FFX_EFFECT_JP
#define LAST_HIT_MOTION MsEffectSetMotion(g_caster_id, 114)
#else
#define LAST_HIT_MOTION MsEffectPlayEndMotion(g_effect_id)
#endif
#define WAIT_FOR_MOTION
#include "shared/battle/damage/multi_hit_director.inc.c"
