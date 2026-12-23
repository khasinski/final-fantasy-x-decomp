#ifndef FFX_09693_PAIRED_EFFECT_H
#define FFX_09693_PAIRED_EFFECT_H

#include "p6_pair.h"
#include "p6_fade_model.h"

/* This variant activates only the first emitter in the pair. */
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float fade;
    int timer, count, side;
    EgoPairActor *actor, *lead;
    u8 pad34[12];
    u8 origin[0x80];
    EgoVec scale;
    u8 padF0[0x60];
    EgoIVec rotation;
    u8 attachment[0x40];
    EgoStdMat transform;
    u8 pad310[0x150];
    u8 effect[0x100];
    u8 pad560[0x100];
    PairEmitter emitter;
    u8 pad6C0[0x60];
    PairOrigin shared;
    u8 buffer[0x3CE0];
} SideEffect;

typedef struct {
    void *task;
    SideEffect *work;
} SideTask;

extern PairPalette D_01B004F0[];
void power_wave_side_beam_task(SideTask *);
void power_wave_side_beam_start(SideEffect *, EgoPairActor *, EgoPairActor *, s32, EgoVec *, EgoStdMat *);
void power_wave_chr_glow_start(EgoFadeModel *, EgoPairActor *, EgoStdMat *, void *, s32);

#endif
