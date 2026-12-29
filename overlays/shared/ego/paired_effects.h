#ifndef FFX_P6_PAIR_H
#define FFX_P6_PAIR_H

#include "shared/ego/character/effect_character.h"
#include "effect_scheduler.h"

/* Animations 178 through 180 trigger two effects for each side. */
typedef EgoChr EgoPairActor;

typedef struct {
    s32 first, second;
} EgoPairModes;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer, side;
    EgoPairActor *actor;
    u8 pad28[8];
    EgoVec origin, scale;
    EgoVec *secondOrigin;
    u8 pad94[12];
    EgoVec secondScale;
} EgoPairState;

typedef struct {
    EgoPairState common;
    EgoStdMat first, second;
    EgoNdPart firstEffect, secondEffect;
} EgoPair9622;

typedef struct {
    EgoPairState common;
    u8 padD0[0x90];
    EgoStdMat first, second;
    EgoStdMat *parent;
    u8 pad404[12];
    EgoNdPart firstEffect, secondEffect;
} EgoPair9693;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    EgoVec origin;
    u8 pad50[4];
    float remaining;
    u8 pad58[8];
    EgoVec scale;
    EgoStdMat transform;
    EgoNdPart effect;
} EgoDecayEffect;

typedef struct {
    u8 col[8];
    u8 pad08[0x1C];
    float lerp;                 /* 0x24 KeThCfg.lerp */
    u8 pad28[0x28];
} PairPalette;

typedef struct {
    EgoVec position;
    EgoFloat4 offset;
    u8 pad40[0x10];
} PairOrigin;

typedef struct {
    EgoNode node;
    u8 pad1C[0x18];
    u8 flags34;
    u8 pad35[0x1F];
    u8 flags54;
    u8 pad55[11];
} PairEmitter;

#endif
