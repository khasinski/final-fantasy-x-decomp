/* Effect 09595 (Gravija): starts the scene. The caster plays its motions and gets a particle at its bone 153. After
 * 70 frames a second particle starts at some distance from the caster, and 130 frames later the result is applied to
 * all targets at once; each particle has its own sound. The effect ends when the motions and the particles are done.
 * Negation (09598) is built in the same way. */
#define SCENE_INIT boss_gravija_alt_scene_init
#define BLAST_OFFSET_X -400.0f
#include "group11/09513_left_fin_gravija/boss_gravija_scene.inc.c"
