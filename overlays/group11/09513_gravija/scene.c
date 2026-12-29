/* Effect 09513 (Gravija): init of the scene, for two enemy commands of this name. One particle follows bone 153 of
 * the caster from the start. A second one starts after 70 frames beside the caster, and 130 frames later the damage
 * is applied to all targets. The caster plays three motions. Other effects with the name Gravija are 09519 and 09595;
 * the callback for bone 153 is also used by Negation (09514). */
#define SCENE_INIT boss_gravija_scene_init
#define BLAST_OFFSET_X 400.0f
#include "shared/boss_gravija_scene.inc.c"
