#ifndef FFX_09622_PAIRED_EFFECT_H
#define FFX_09622_PAIRED_EFFECT_H

#include "shared/ego/task_and_control_init.h"
#include "shared/ego/paired_effects.h"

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
    EgoBoneMat root;
    EgoStdMat transform[2];
    EgoNdPart effect[2];
    PairEmitter emitter[2];
    PairOrigin shared;
    u8 buffer0[0x18B0];
    u8 buffer1[0x2430];
} PairedEffect;

extern PairPalette g_beam_path_cfgs[];
void power_wave_dual_beam_task(EgoTaskCall *);
void power_wave_dual_beam_start(PairedEffect *, EgoPairActor *, EgoPairActor *, s32, EgoVec *);

#endif
