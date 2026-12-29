/* Effect 09130 (Thundara, Electro Marble, Multi-Thundara): starts the scene. One particle effect at size 0.9 appears
 * at the point where the first target is aimed at, with two sounds, and the background darkens to half. The task in
 * thundara_strike_and_fade.c deals the damage after 0.15 seconds and brings the background back after 1 second. Also used by
 * 09131, the underwater version. The code comes from families/elemental_spells/elemental_spell_scene.inc.c. */
#define OVL_9130_FUNC elemental_spell_ego_scene_init
#define OVL_9130_F1 0.9f
#define OVL_9130_P384_FIRST
#define OVL_9130_HAS_TAIL
#include "families/elemental_spells/elemental_spell_scene.inc.c"
