#define UPDATE_FORMATION_SCENE delta_attack_formation_scene_update
#define SCENE_SHORT_OPENING 1
#define SCENE_MODEL_PARTS
#define SCENE_FINALE_SOUND g_short_finale_sound
#define SCENE_TARGET_CIRCLE delta_attack_place_targets
#define SCENE_BURST_SOUND g_short_burst_sound
#include "../../update_formation_scene.inc.c"
#define DELTA_ATTACK_DRAW delta_attack_formation_alt_draw
#define DELTA_ATTACK_SHORT
#include "../../delta_attack_draw.inc.c"
