#ifndef FFX_09464_EFFECT_H
#define FFX_09464_EFFECT_H

#include "common.h"

typedef union {
    float f[4];
    u_long128 quad;
    unsigned long halves[2];
} EffectVector;

/* Each parameter block starts with a node header used by the effect helpers. */
typedef struct {
    u8 node[0x20];
    EffectVector value;
} VectorNode;

typedef struct {
    u8 node[0x20];
    union {
        u32 angles[4];
        unsigned long halves[2];
    } value;
} RotationNode;

typedef struct {
    u8 pad00[0x20];
    float velocity[4];
    float factors[2];
    u8 pad38[0xC];
    u16 finished;
    u16 pad46;
    u16 triggered;
    u8 pad4A[6];
} EffectMotion;

typedef struct {
    u8 primary[0x100];
    VectorNode position, scale;
    u8 primaryModel[0x150];
    u8 link[0x18];
    u8 sprite[0x27];
    u8 alpha;
    VectorNode secondaryPosition, secondaryScale, rotationInput;
    RotationNode rotation;
    u8 secondaryModel[0x150];
    EffectMotion motion;
    EffectVector reference;
    s16 phase;
    u8 pad562[0xE];
    u8 finalEffect[0x100];
    VectorNode finalPosition;
    u8 finalRotation[0x20];
    u32 finalAngles[4];
    u8 finalModel[0x150];
    float elapsed;
    u8 callbackData[0x24];
} Work09464;

extern VectorNode D_01B00A60;
extern VectorNode D_01B00C70;
extern Work09464 D_01B00E90;
void ronso_seed_cannon_shot_start(Work09464 *);

#endif
