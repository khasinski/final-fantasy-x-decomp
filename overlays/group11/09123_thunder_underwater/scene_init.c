/* Effect 09123 (Thunder, underwater): starts the scene and does the same as the land version 09122: one particle
 * effect at size 0.2 on the first target, two sounds, and the damage after 0.12 seconds from the task in
 * group11/09122_thunder/elemental_strike_damage.c. The code comes from families/elemental_spells/elemental_spell_scene.inc.c. */
#define SPELL_PARTICLE_SCALE 0.2f
#define SPELL_POSITION_BEFORE_INIT
#include "families/elemental_spells/elemental_spell_scene.inc.c"
