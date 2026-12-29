#ifndef OVL_09397_SCENE_H
#define OVL_09397_SCENE_H

#include "shared/color/color_track.h"
#include "common.h"
#include "shared/light/light_mgr.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "shared/particle/particle_shake.h"

typedef struct {
    P8Vec pos;           /* 0x00 */
    P8Vec worldPos;      /* 0x10 */
    float radius;        /* 0x20 */
    float maxRadius;     /* 0x24 */
    int timer;           /* 0x28 */
    int duration;        /* 0x2C */
    int phase;           /* 0x30 */
    u8 pad34[0xC];
} DissolveSphere;

typedef struct {
    P8PObj parts[12];    /* 0x0000 */
    float casterPitch;            /* 0x0E40 */
    float casterYaw;     /* 0x0E44 */
    float casterRoll;            /* 0x0E48 */
    float casterRotW;            /* 0x0E4C */
    P8Vec casterPos;     /* 0x0E50 */
    ColorTrack flashes[4]; /* 0x0E60 */
    ParticleShake shake; /* 0x10E0 */
    P8Fade fades[2];     /* 0x1110 */
    LightMgr lightMgr;   /* 0x1190 */
    DissolveSphere spheres[1]; /* 0x1400 */
    P8Task *dissolveTask; /* 0x1440 */
    int hsvFrames;       /* 0x1444 */
    float uvScroll;      /* 0x1448 */
    s32 uvFadeIn;        /* 0x144C */
    s32 uvFadeInMax;     /* 0x1450 */
    s32 uvFadeOut;       /* 0x1454 */
    s32 uvFadeOutMax;    /* 0x1458 */
    int done;            /* 0x145C */
} DissolveDeathWork;

#if defined(__R5900__)
typedef char check_09397_layout[
    sizeof(DissolveSphere) == 0x40 &&
    offsetof(DissolveDeathWork, casterYaw) == 0x0E44 &&
    offsetof(DissolveDeathWork, casterPos) == 0x0E50 &&
    offsetof(DissolveDeathWork, flashes) == 0x0E60 &&
    offsetof(DissolveDeathWork, shake) == 0x10E0 &&
    offsetof(DissolveDeathWork, fades) == 0x1110 &&
    offsetof(DissolveDeathWork, lightMgr) == 0x1190 &&
    offsetof(DissolveDeathWork, spheres) == 0x1400 &&
    offsetof(DissolveDeathWork, dissolveTask) == 0x1440 &&
    offsetof(DissolveDeathWork, hsvFrames) == 0x1444 &&
    offsetof(DissolveDeathWork, uvScroll) == 0x1448 &&
    offsetof(DissolveDeathWork, done) == 0x145C ? 1 : -1];
#endif

#endif /* OVL_09397_SCENE_H */
