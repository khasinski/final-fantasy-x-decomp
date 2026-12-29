/* Effect 09712: The short version of the scene in 09711, built from the same code as the short Delta Attack (09655).
 * After 20 frames it hides the caster and the two characters with the neighboring ids and goes straight to the burst
 * over the circle of targets; then come the sparks, the damage and the final motions of the three. The opening, the
 * flight and the beam triangle are left out. */
#define UPDATE_FORMATION_SCENE delta_attack_formation_scene_update
#define SCENE_SHORT_OPENING 1
#define SCENE_FINALE_SOUND g_short_finale_sound
#define SCENE_TARGET_CIRCLE scene_formation_place_circle
#define SCENE_BURST_SOUND g_short_burst_sound
#include "group11/09559_delta_attack/formation_scene_update.inc.c"
#define DELTA_ATTACK_DRAW delta_attack_formation_alt_draw
#define DELTA_ATTACK_SHORT
#include "group11/09559_delta_attack/delta_attack_draw.inc.c"
