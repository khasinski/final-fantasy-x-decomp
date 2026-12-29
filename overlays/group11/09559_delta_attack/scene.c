/* Effect 09559 (Delta Attack): per-frame update of the scene; the code is in overlays/shared/update_formation_scene.inc.c,
 * shared with the short version 09655 and with 09711 and 09712. The caster and the two characters next to it in the
 * battle order rise high into the air, beams join the three, and a shot falls on the circle of targets, which take
 * the damage. The init is in shared/delta_attack_scene_init.c. */
#define UPDATE_FORMATION_SCENE delta_attack_formation_scene_update
#define SCENE_SHORT_OPENING 0
#define SCENE_MODEL_PARTS
#define SCENE_FINALE_SOUND g_finale_sound
#define SCENE_TARGET_CIRCLE delta_attack_place_targets
#define SCENE_BURST_SOUND g_burst_sound
#include "shared/update_formation_scene.inc.c"
#define DELTA_ATTACK_DRAW delta_attack_formation_draw
#include "shared/delta_attack_draw.inc.c"
