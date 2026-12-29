#ifndef FFX_MAGUS_SCENE_H
#define FFX_MAGUS_SCENE_H

#include "shared/particle/trail/animated_trail.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "shared/color/color_track.h"
#include "shared/target/effect_target_table.h"
#include "shared/draw/screen/screen_projection.h"

/* The summon of the Magus Sisters (09555, 09646) and of the dark ones (09633). The sisters come as three models that
 * the scene loads itself; they take the chr ids 0x20 to 0x22 and are targets 3 (left), 4 (center) and 5 (right). */

/* The models of the three sisters: their place in the target list, their battle character and their model file. */
enum {
    MAGUS_LEFT_TARGET = 3, MAGUS_CENTER_TARGET, MAGUS_RIGHT_TARGET,
    MAGUS_LEFT_CHR = 0x20, MAGUS_CENTER_CHR, MAGUS_RIGHT_CHR,
    MAGUS_LEFT_MODEL = 0x301A, MAGUS_CENTER_MODEL, MAGUS_RIGHT_MODEL
};

#define MAGUS_MODELS (MAGUS_SISTERS + 3) /* pose of the model of the left sister */

typedef struct MagusParticle MagusParticle;
typedef void (*MagusParticleFn)(MagusParticle *);

/* P8PObj with its vectors as plain arrays: the code of these scenes does not match with the union P8Vec,
 * whose stores the compiler keeps in order with the integer stores around them. */
struct MagusParticle {
    u8 pad00[0x60];
    float scale[4];         /* 0x60 */
    u8 pad70[0x50];
    float rot[4];           /* 0xC0 */
    float trans[4];         /* 0xD0 */
    float offset[4];        /* 0xE0 */
    u8 padF0[0x14];
    MagusParticleFn on_tick;    /* 0x104 */
    u8 pad108[0x28];
};

typedef struct {
    P8Vec rotation;
    P8Vec position;
} MagusPose;

#endif
