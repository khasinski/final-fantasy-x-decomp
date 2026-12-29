#ifndef OVL_09249_SCENE_WORK_H
#define OVL_09249_SCENE_WORK_H

#include "shared/battle/effect_types.h"
#include "shared/sound/sound_and_fade.h"

typedef struct {
    P8PObj particles[3];            /* 0x000 around the actor, on the target, behind the actor */
    float actorMatrix[3][4];        /* 0x390 its last row is drawnPosition */
    P8Vec drawnPosition;            /* 0x3C0 */
    s32 pitch;                      /* 0x3D0 rotation of the actor */
    float yaw;
    s32 roll;
    s32 rotationW;
    P8Vec position;                 /* 0x3E0 of the actor */
    P8Vec startPosition;            /* 0x3F0 */
    P8Fade darken;                  /* 0x400 */
    P8Fade brighten;                /* 0x440 */
    P8SoundSequence spawnSound;     /* 0x480 */
    u8 pad4B4[0x0C];
    P8SoundSequence impactSound;    /* 0x4C0 */
    u8 pad4F4[0x0C];
    P8SoundSequence arrivalSound;   /* 0x500 */
    u8 pad534[0x0C];
    s32 alpha;                      /* 0x540 of the actor, 128 = opaque */
    s32 moveFrames;                 /* 0x544 frames left */
    s32 moveDelay;                  /* 0x548 */
    s32 holdFrames;                 /* 0x54C */
    s32 fadeFrames;                 /* 0x550 */
    s32 state;                      /* 0x554 */
    s32 done;                       /* 0x558 */
} AngelSceneWork;

#if defined(__R5900__)
typedef char AngelSceneWorkLayout[
    offsetof(AngelSceneWork, drawnPosition) == 0x3C0 && offsetof(AngelSceneWork, brighten.remaining) == 0x46C &&
    offsetof(AngelSceneWork, arrivalSound) == 0x500 && offsetof(AngelSceneWork, alpha) == 0x540 &&
    offsetof(AngelSceneWork, done) == 0x558 ? 1 : -1];
#endif

extern AngelSceneWork *g_scene_work;

#endif
