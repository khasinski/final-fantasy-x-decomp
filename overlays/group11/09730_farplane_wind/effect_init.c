/* Effect 09730 (Farplane Wind): init of the scene, the same source as Death Fury (09487). It loads the particles, the
 * sounds and the character model 0x3015, which Death (09142) also uses, and starts a list of seven timed entries. The
 * screen gets darker and the model appears behind the caster with particles around it. From frame 75 the hits follow,
 * 15 frames apart, each with particle, sound and damage; then the model fades out. */
#define EFFECT_SETUP reaper_effect_setup
#define EFFECT_COUNT 7
#include "families/death_magic/sound_and_ring_init.inc"
