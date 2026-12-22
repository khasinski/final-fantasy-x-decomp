#ifndef FFX_P6_PAIR_H
#define FFX_P6_PAIR_H

#include "p6_overlay.h"

/* Animations 178 through 180 trigger two effects for each side. */
typedef struct {
    u8 pad00[0x54];
    s32 animation;
    s32 word58;
    u8 pad5C[0x44];
} EgoPairActor;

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
    u8 firstEffect[0x100], secondEffect[0x100];
} EgoPair9622;

typedef struct {
    EgoPairState common;
    u8 padD0[0x90];
    EgoStdMat first, second;
    EgoStdMat *parent;
    u8 pad404[12];
    u8 firstEffect[0x100], secondEffect[0x100];
} EgoPair9693;

typedef struct {
    void *task;
    EgoPair9622 *work;
} EgoPairTask9622;

typedef struct {
    void *task;
    EgoPair9693 *work;
} EgoPairTask9693;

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
    u8 effect[0x100];
} EgoDecayEffect;

typedef struct {
    void *task;
    EgoDecayEffect *work;
} EgoDecayTask;

typedef struct {
    u8 col[8];
    u8 pad08[0x1C];
    float f24;
    u8 pad28[0x28];
} PairPalette;

typedef struct {
    EgoVec position;
    EgoFloat4 offset;
    u8 pad40[0x10];
} PairOrigin;

typedef struct {
    u8 pad00[0x34];
    u8 flags34;
    u8 pad35[0x1F];
    u8 flags54;
    u8 pad55[11];
} PairEmitter;

#endif
