/* Effect 09487 (Death Fury): init of the scene. It loads the particles, the sounds and the character model 0x3015,
 * which Death (09142) also uses, and starts a list of eight timed entries. From frame 15 the screen gets darker and
 * the model appears with particles around it. From frame 75 the hits follow, 15 frames apart, each with a particle
 * and sound on its target and then the damage. After the last hit the model fades out. */
#define EFFECT_SETUP reaper_effect_setup
#define EFFECT_COUNT 8
#include "families/death_magic/sound_and_ring_init.inc"
