#ifndef OVL_09374_SCENE_H
#define OVL_09374_SCENE_H

#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart parts[4]; /* 0x020 */
    EgoVec pos[4];      /* 0x420 */
    EgoVec scl[4];      /* 0x4E0 */
    EgoVec basePos;     /* 0x5A0 */
    EgoStdMat mats[4];  /* 0x5D0 */
    float time;         /* 0xB10 */
    int step;           /* 0xB14 */
    int idx;            /* 0xB18 */
} BossFireBurstCtx;

typedef struct {
    EgoTask task;       /* 0x00 */
    u32 state;          /* 0x18 */
    float elapsed;      /* 0x1C */
    float phaseTime;    /* 0x20 */
    int launched;       /* 0x24 */
    int timer;          /* 0x28 */
    int nextIdx;        /* 0x2C */
} BossFireSceneState;

#if defined(__R5900__)
typedef char check_09374_layout[
    offsetof(BossFireBurstCtx, parts) == 0x020 &&
    offsetof(BossFireBurstCtx, basePos) == 0x5A0 &&
    offsetof(BossFireBurstCtx, mats) == 0x5D0 &&
    offsetof(BossFireBurstCtx, time) == 0xB10 &&
    sizeof(BossFireBurstCtx) == 0xB20 &&
    offsetof(BossFireSceneState, state) == 0x18 &&
    offsetof(BossFireSceneState, nextIdx) == 0x2C ? 1 : -1];
#endif

#endif /* OVL_09374_SCENE_H */
