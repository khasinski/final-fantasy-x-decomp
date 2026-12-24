/* Effect 09122 (Thunder): starts the scene. One particle effect at size 0.2 appears at the point where the first
 * target is aimed at, with two sounds. The damage follows after 0.12 seconds from the task in ovl_09122_1388.c. The
 * code comes from ovl_9130_eff.inc.c, which 09123, 09125 and 09130 also use with other settings. */
#define OVL_9130_FUNC elemental_spell_ego_scene_init
#define OVL_9130_F1 0.2f
#define OVL_9130_2FB8_AFTER
#include "../../ovl_9130_eff.inc.c"
