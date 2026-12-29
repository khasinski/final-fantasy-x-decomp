#ifndef OVL_09319_SCENE_H
#define OVL_09319_SCENE_H

#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"

typedef struct {
    P8Vec cloneRot;               /* 0x000 */
    P8Vec clonePos;               /* 0x010 */
    u8 pad20[0x40];
    u8 targetSoundSeq[0x40];      /* 0x060 */
    P8SoundFollower soundFollower; /* 0x0A0 */
    u8 padFC[0x08];
    float cloneScale;             /* 0x104 */
    s32 phase;                    /* 0x108 */
    s32 timer;                    /* 0x10C */
    s32 finished;                 /* 0x110 */
} VoodooWork;

#if defined(__R5900__)
typedef char check_09319_layout[
    offsetof(VoodooWork, clonePos) == 0x010 &&
    offsetof(VoodooWork, targetSoundSeq) == 0x060 &&
    offsetof(VoodooWork, soundFollower) == 0x0A0 &&
    offsetof(VoodooWork, cloneScale) == 0x104 &&
    offsetof(VoodooWork, phase) == 0x108 &&
    offsetof(VoodooWork, timer) == 0x10C &&
    offsetof(VoodooWork, finished) == 0x110 ? 1 : -1];
#endif

#endif /* OVL_09319_SCENE_H */
