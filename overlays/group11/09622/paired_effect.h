#ifndef FFX_09622_PAIRED_EFFECT_H
#define FFX_09622_PAIRED_EFFECT_H

#include "p6_pair.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    float fade;
    int timer, count, side;
    EgoPairActor *actor, *lead;
    u8 pad34[12];
    PairOrigin origin[2];
    EgoVec scale[2];
    EgoIVec rotation[2];
    EgoStdMat root;
    s32 word2F0, mode;
    u8 pad2F8[8];
    EgoStdMat transform[2];
    u8 effect[2][0x100];
    PairEmitter emitter[2];
    PairOrigin shared;
    u8 buffer0[0x18B0];
    u8 buffer1[0x2430];
} PairedEffect;

typedef struct {
    void *task;
    PairedEffect *work;
} PairedEffectTask;

extern PairPalette D_01B004F0[];
void power_wave_dual_beam_task(PairedEffectTask *);
void power_wave_dual_beam_start(PairedEffect *, EgoPairActor *, EgoPairActor *, s32, EgoVec *);

#endif
