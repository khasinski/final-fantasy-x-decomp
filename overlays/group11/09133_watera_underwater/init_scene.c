/* Effect 09133 (Watera, underwater; also Fish Scale): starts the scene, called at the end of watera_init. Particles
 * and a sound start at the first target and the map is dimmed to half brightness. The task set up here applies the
 * damage after 0.5 seconds and brings the map light back after 1 second. The code is the shared start function in
 * overlays/families/elemental_spells/elemental_spell_scene.inc.c; only its options are set here. */
#define OVL_9130_FUNC elemental_spell_ego_scene_init
#define OVL_9130_F1 1.1f
#define OVL_9130_P384_LAST
#define OVL_9130_SINGLE_AD10
#define OVL_9130_HAS_TAIL
#include "families/elemental_spells/elemental_spell_scene.inc.c"
