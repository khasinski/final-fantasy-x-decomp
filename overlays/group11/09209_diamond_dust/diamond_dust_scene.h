#ifndef FFX_09209_SCENE_H
#define FFX_09209_SCENE_H

#include "common.h"
#include "shared/battle/effect_types.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/trail/model_trail.h"
#include "shared/color/color_track.h"
#include "shared/draw/blur/blur_track.h"
#include "shared/particle/trail/animated_trail.h"
#include "shared/draw/screen/screen_projection.h"

/* One piece of the broken ice (0xD0 bytes, matches overlays/group11/09209_diamond_dust/shards_update.inc.c). */
typedef struct {
    float pos[4], angles[4], velocity[4], acceleration[4], angularVelocity[4], angularAccel[4];
    float lightAngles[4], lightStep[4], scale[4];
    float uv[2], uvStep[2];
    s32 fadeDuration, fadeLeft, hold, delay, scaleDuration, scaleLeft, color1, color2, material, drawFlags;
    u8 pad[8];
} DiamondDustShard;

/* Scene work of Diamond Dust (09209 full, 0x62C0 bytes). */
typedef struct {
    FadeActor particles[8];                 /* 0x0000 */
    float casterMtx[4][4];                  /* 0x0980 */
    float casterRot[4];                     /* 0x09C0 */
    float casterPos[4];                     /* 0x09D0 */
    float casterStartPos[4];                /* 0x09E0 */
    float focusPos[4];                      /* 0x09F0 */
    DiamondDustShard shards[100];           /* 0x0A00 */
    ColorTrack freezeFlash;                 /* 0x5B40 */
    ColorTrack shatterFlash;                /* 0x5BE0 */
    BlurTrack handChargeBlur;               /* 0x5C80 */
    BlurTrack shatterBlur;                  /* 0x5C9C */
    u8 pad5CB8[0x68];
    P8Fade darkenFade;                      /* 0x5D20 */
    P8Fade restoreFade;                     /* 0x5D60 */
    u8 pad5DA0[0x20];
    ScreenProjection zoomBlurs[2];          /* 0x5DC0 */
    AnimatedTrail handTrail;                /* 0x6040 */
    P8Task *shardsTask;                     /* 0x6270 */
    P8Task *shivaMdcTask;                   /* 0x6274 */
    float casterYaw;                        /* 0x6278 */
    s32 targetMotionSpeeds[8];              /* 0x627C */
    s32 handTrailFramesLeft;                /* 0x629C */
    s32 trailParticleFramesLeft;            /* 0x62A0 */
    s32 shardsDamageCountdown;              /* 0x62A4 */
    s32 shivaMdcFadeFramesLeft;             /* 0x62A8 */
    s32 iceBlockParticle;                   /* 0x62AC */
    s32 done;                               /* 0x62B0 */
} DiamondDustScene;

#if defined(__R5900__)
typedef char DiamondDustSceneLayout[
    sizeof(DiamondDustShard) == 0xD0 &&
    offsetof(DiamondDustScene, casterMtx) == 0x0980 &&
    offsetof(DiamondDustScene, casterPos) == 0x09D0 &&
    offsetof(DiamondDustScene, focusPos) == 0x09F0 &&
    offsetof(DiamondDustScene, shards) == 0x0A00 &&
    offsetof(DiamondDustScene, freezeFlash) == 0x5B40 &&
    offsetof(DiamondDustScene, handChargeBlur) == 0x5C80 &&
    offsetof(DiamondDustScene, darkenFade) == 0x5D20 &&
    offsetof(DiamondDustScene, restoreFade) == 0x5D60 &&
    offsetof(DiamondDustScene, zoomBlurs) == 0x5DC0 &&
    offsetof(DiamondDustScene, handTrail) == 0x6040 &&
    offsetof(DiamondDustScene, shardsTask) == 0x6270 &&
    offsetof(DiamondDustScene, shivaMdcTask) == 0x6274 &&
    offsetof(DiamondDustScene, casterYaw) == 0x6278 &&
    offsetof(DiamondDustScene, targetMotionSpeeds) == 0x627C &&
    offsetof(DiamondDustScene, handTrailFramesLeft) == 0x629C &&
    offsetof(DiamondDustScene, shivaMdcFadeFramesLeft) == 0x62A8 &&
    offsetof(DiamondDustScene, iceBlockParticle) == 0x62AC &&
    offsetof(DiamondDustScene, done) == 0x62B0 &&
    sizeof(DiamondDustScene) == 0x62C0 ? 1 : -1];
#endif

extern void diamond_dust_get_hand_pos(void *out);

#endif
