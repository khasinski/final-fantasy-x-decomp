/* Effect 09711: The full scene of Delta Attack (09559) again, from the same code but without its special cases for
 * hidden model parts of the first target and for other endings. This per-frame state machine moves the caster and the
 * two characters with the neighboring ids into the air, joins them in a triangle of beams, fires the burst at the
 * targets, deals the damage and puts everybody back. 09712 is the short version that starts with the burst. */
#define UPDATE_FORMATION_SCENE delta_attack_formation_scene_update
#define SCENE_SHORT_OPENING 0
#define SCENE_FINALE_SOUND g_finale_sound
#define SCENE_TARGET_CIRCLE scene_formation_place_circle
#define SCENE_BURST_SOUND g_burst_sound
#include "group11/09559_delta_attack/formation_scene_update.inc.c"
#define DELTA_ATTACK_DRAW delta_attack_formation_draw
#include "group11/09559_delta_attack/delta_attack_draw.inc.c"
