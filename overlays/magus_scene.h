#ifndef FFX_MAGUS_SCENE_H
#define FFX_MAGUS_SCENE_H

#include "p8_effects.h"
#include "color_track.h"
#include "effect_target_table.h"
#include "particle_pose.h"
#include "screen_projection.h"

/* The summon of the Magus Sisters (09646) and of the dark ones (09633). The sisters come as three models that the scene
 * loads itself; they take the chr ids 0x20 to 0x22 and are targets 3 (left), 4 (center) and 5 (right). */

typedef struct {
    float rotation[4];
    float position[4];
} MagusPose;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) MagusVec;

typedef union {
    P8PObj objects[20];
    ParticlePoseView poses[20];
} MagusParticles;

#endif
