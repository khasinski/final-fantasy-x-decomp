#ifndef OVL_09394_SCENE_H
#define OVL_09394_SCENE_H

#include "common.h"
#include "shared/light/light_mgr.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "shared/particle/particle_shake.h"

typedef struct {
    P8PObj parts[8];         /* 0x000 */
    float casterPitch;                /* 0x980 */
    float casterYaw;         /* 0x984 */
    float casterRoll;                /* 0x988 */
    float casterRotW;                /* 0x98C */
    P8Vec casterPos;         /* 0x990 */
    u8 pad9A0[0x178];
    ParticleShake shakes[3]; /* 0xB18 */
    u8 padBA8[0x8];
    P8Fade fades[2];         /* 0xBB0 */
    LightMgr lightMgr;       /* 0xC30 */
    float uvScroll;          /* 0xEA0 */
    s32 fadeInFrames;        /* 0xEA4 */
    s32 fadeInDuration;      /* 0xEA8 */
    s32 fadeOutFrames;       /* 0xEAC */
    s32 fadeOutDuration;     /* 0xEB0 */
    s32 moteTimer;           /* 0xEB4 */
    s32 moteMaxTimer;        /* 0xEB8 */
    s32 done;                /* 0xEBC */
} Metamorphosis2Work;

#if defined(__R5900__)
typedef char check_09394_layout[
    offsetof(Metamorphosis2Work, casterYaw) == 0x984 &&
    offsetof(Metamorphosis2Work, casterPos) == 0x990 &&
    offsetof(Metamorphosis2Work, shakes) == 0xB18 &&
    offsetof(Metamorphosis2Work, fades) == 0xBB0 &&
    offsetof(Metamorphosis2Work, lightMgr) == 0xC30 &&
    offsetof(Metamorphosis2Work, uvScroll) == 0xEA0 &&
    offsetof(Metamorphosis2Work, moteTimer) == 0xEB4 &&
    offsetof(Metamorphosis2Work, done) == 0xEBC ? 1 : -1];
#endif

#endif /* OVL_09394_SCENE_H */
