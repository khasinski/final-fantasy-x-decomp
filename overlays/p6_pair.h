#ifndef FFX_P6_PAIR_H
#define FFX_P6_PAIR_H

#include "p6_overlay.h"

/* Animations 178 through 180 trigger two effects for each side. */
typedef struct {
    u8 pad00[0x54];
    s32 animation;
    s32 word58;
    u8 pad5C[0x44];
} P6PairActor;

typedef struct {
    s32 first, second;
} P6PairModes;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer, side;
    P6PairActor *actor;
    u8 pad28[8];
    P6Node30 origin, scale;
    P6Node30 *secondOrigin;
    u8 pad94[12];
    P6Node30 secondScale;
} P6PairState;

typedef struct {
    P6PairState common;
    P6Obj150 first, second;
    u8 firstEffect[0x100], secondEffect[0x100];
} P6Pair9622;

typedef struct {
    P6PairState common;
    u8 padD0[0x90];
    P6Obj150 first, second;
    P6Obj150 *parent;
    u8 pad404[12];
    u8 firstEffect[0x100], secondEffect[0x100];
} P6Pair9693;

typedef struct {
    void *task;
    P6Pair9622 *work;
} P6PairTask9622;

typedef struct {
    void *task;
    P6Pair9693 *work;
} P6PairTask9693;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    P6Node30 origin;
    u8 pad50[4];
    float remaining;
    u8 pad58[8];
    P6Node30 scale;
    P6Obj150 transform;
    u8 effect[0x100];
} P6DecayEffect;

typedef struct {
    void *task;
    P6DecayEffect *work;
} P6DecayTask;

typedef struct {
    u8 col[8];
    u8 pad08[0x1C];
    float f24;
    u8 pad28[0x28];
} PairPalette;

typedef struct {
    P6Node30 position;
    P6Vec offset;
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
