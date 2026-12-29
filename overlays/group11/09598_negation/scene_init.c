/* Effect 09598 (Negation): starts the scene. A particle follows bone 153 of the caster. After 70 frames a second one
 * starts at some distance from the caster, turned by 90 degrees against it, and 130 frames later the result is
 * applied to all targets at once; each particle has its own sound. The effect ends when both particles are finished.
 * Gravija (09595) is built in the same way, but also plays motions of the caster. */
#define SCENE_INIT boss_negation_variant_scene_init
#define BLAST_OFFSET_Z -200.0f
#include "group11/09514_negation/boss_negation_scene.inc.c"
