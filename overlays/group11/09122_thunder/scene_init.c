/* Effect 09122 (Thunder): starts the scene. One particle effect at size 0.2 appears at the point where the first
 * target is aimed at, with two sounds. The damage follows after 0.12 seconds from the task in group11/09122_thunder/elemental_strike_damage.c. The
 * code comes from families/elemental_spells/elemental_spell_scene.inc.c, which 09123, 09125 and 09130 also use with other settings. */
#define SPELL_PARTICLE_SCALE 0.2f
#define SPELL_POSITION_AFTER_MATRIX
#include "families/elemental_spells/elemental_spell_scene.inc.c"
