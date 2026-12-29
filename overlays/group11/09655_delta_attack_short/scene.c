/* Effect 09655 (Delta Attack, short version of 09559): per-frame update of the scene; the code is in
 * overlays/group11/09559_delta_attack/formation_scene_update.inc.c. After 20 frames it hides the three attackers and the battle map; the
 * targets, made smaller, stand in a circle, a streak comes down on them and bursts. Unless FFXGetLang() is 1, single
 * hits land during the burst. Then the map returns, all targets take damage and the attackers appear again. */
#define UPDATE_FORMATION_SCENE delta_attack_formation_scene_update
#define SCENE_SHORT_OPENING 1
#define SCENE_MODEL_PARTS
#define SCENE_FINALE_SOUND g_short_finale_sound
#define SCENE_TARGET_CIRCLE delta_attack_place_targets
#define SCENE_BURST_SOUND g_short_burst_sound
#include "group11/09559_delta_attack/formation_scene_update.inc.c"
#define DELTA_ATTACK_DRAW delta_attack_formation_alt_draw
#define DELTA_ATTACK_SHORT
#include "group11/09559_delta_attack/delta_attack_draw.inc.c"
