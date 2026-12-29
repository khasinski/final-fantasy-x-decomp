#ifndef OVL_09393_SCENE_H
#define OVL_09393_SCENE_H

#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "shared/particle/particle_shake.h"

typedef struct {
    u8 pad0000[0x4C0];
    P8PObj impact[5];         /* 0x04C0 */
    P8PObj biteA[6];          /* 0x0AB0 */
    P8PObj biteB[6];          /* 0x11D0 */
    P8Mtx headMtx[3];         /* 0x18F0 */
    P8Vec headRot[3];         /* 0x19B0 */
    P8Vec headPos[3];         /* 0x19E0 */
    float casterPitch;        /* 0x1A10 */
    float casterYaw;          /* 0x1A14 */
    float casterRoll;         /* 0x1A18 */
    float casterRotW;         /* 0x1A1C */
    P8Vec casterPos;          /* 0x1A20 */
    ParticleShake shake;      /* 0x1A30 */
    P8Fade fade;              /* 0x1A60 */
    u8 pad1AA0[0x40];
    u8 biteSoundSeq[6][0x40]; /* 0x1AE0 */
    int finished;             /* 0x1C60 */
} HellbiterWork;

#if defined(__R5900__)
typedef char check_09393_layout[
    offsetof(HellbiterWork, impact) == 0x04C0 &&
    offsetof(HellbiterWork, biteA) == 0x0AB0 &&
    offsetof(HellbiterWork, biteB) == 0x11D0 &&
    offsetof(HellbiterWork, headMtx) == 0x18F0 &&
    offsetof(HellbiterWork, headRot) == 0x19B0 &&
    offsetof(HellbiterWork, headPos) == 0x19E0 &&
    offsetof(HellbiterWork, casterYaw) == 0x1A14 &&
    offsetof(HellbiterWork, casterPos) == 0x1A20 &&
    offsetof(HellbiterWork, shake) == 0x1A30 &&
    offsetof(HellbiterWork, fade) == 0x1A60 &&
    offsetof(HellbiterWork, biteSoundSeq) == 0x1AE0 &&
    offsetof(HellbiterWork, finished) == 0x1C60 ? 1 : -1];
#endif

extern void effect_target_set_hide_effect(int idx, int val);

#endif /* OVL_09393_SCENE_H */
