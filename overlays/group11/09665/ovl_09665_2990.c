/* Effect 09665: starts one hit of an attack at one target: a particle and a sound at a slightly random place, on the
 * ground for a target that does not fly. The scene task in 09664/ovl_09664_p6_2d50.c calls it once per hit; the task
 * in ovl_09665_p6_2848.c applies the damage half a second later and cleans up. No battle command uses this effect;
 * the code is shared with Watera Fury (09458). */
#define OVL_9458_FUNC water_fury_ego_scene_init
#define OVL_9458_M5 0
#include "../../ovl_9458_eff.inc.c"
