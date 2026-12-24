#ifndef FFX_09360_SCENE_H
#define FFX_09360_SCENE_H

#include "color_track.h"
#include "p8_effects.h"

/* Scene work of spark_death (09360). */
typedef struct {
    ColorTrack flash;           /* 0x000 */
    P8Fade fades[2];            /* 0x0A0 */
    int motionDone;             /* 0x120 */
    int scriptDone;             /* 0x124 */
} SparkDeathWork;

#if defined(__R5900__)
typedef char SparkDeathWorkLayout[
    offsetof(SparkDeathWork, fades) == 0x0A0 &&
    offsetof(SparkDeathWork, motionDone) == 0x120 &&
    offsetof(SparkDeathWork, scriptDone) == 0x124 ? 1 : -1];
#endif

struct AnimatedParticleSlot;
extern struct AnimatedParticleSlot *animated_particle_pool_alloc(void);

#endif
