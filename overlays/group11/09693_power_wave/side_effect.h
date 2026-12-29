#ifndef FFX_09693_PAIRED_EFFECT_H
#define FFX_09693_PAIRED_EFFECT_H

#include "shared/ego/paired_effects.h"
#include "shared/ego/character/model_fade.h"

/* This variant activates only the first emitter in the pair. */
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float fade;
    int timer, count, side;
    EgoPairActor *actor, *lead;
    u8 pad34[12];
    EgoVec origin;
    u8 padA0[0x50];
    EgoVec scale;
    u8 padF0[0x60];
    EgoIVec rotation;
    EgoVec attachment;
    u8 pad1B0[0x10];
    EgoStdMat transform;
    u8 pad310[0x150];
    EgoNdPart effect;
    u8 pad560[0x100];
    PairEmitter emitter;
    u8 pad6C0[0x60];
    PairOrigin shared;
    u8 buffer[0x3CE0];
} SideEffect;

extern PairPalette g_beam_path_cfgs[];
void power_wave_side_beam_task(EgoTaskCall *);
void power_wave_side_beam_start(SideEffect *, EgoPairActor *, EgoPairActor *, s32, EgoVec *, EgoStdMat *);
void power_wave_chr_glow_start(EgoFadeModel *, EgoPairActor *, EgoStdMat *, void *, s32);

#endif
