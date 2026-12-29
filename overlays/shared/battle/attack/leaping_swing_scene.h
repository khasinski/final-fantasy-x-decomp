#ifndef OVL_09316_SCENE_H
#define OVL_09316_SCENE_H

#include "shared/ego/character/chrs.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"

typedef struct LeapingSwingDelayWork {
    EgoTask task;               /* 0x00 */
    unsigned int state;         /* 0x18 */
    u8 pad1C[0x20];             /* 0x1C */
    int timer;                  /* 0x3C */
} LeapingSwingDelayWork;

typedef struct LeapingSwingScene {
    EgoTask task;               /* 0x00 */
    u32 state;                  /* 0x18 */
    u8 pad1C[0x0C];             /* 0x1C */
    s32 counter28;              /* 0x28 */
    s32 counter2C;              /* 0x2C */
    EgoChr *node;               /* 0x30 */
    u8 pad34[0x0C];             /* 0x34 */
    u8 sub40[0x40];             /* 0x40 */
} LeapingSwingScene;

typedef struct EgoChrPos2Local {
    EgoVec base;                /* 0x00 */
    float off_x;                /* 0x30 */
    s32 off_y_zero;             /* 0x34: float off_y, written as int 0 in 26a0.c */
    float off_z;                /* 0x38 */
    EgoChr *chr;                /* 0x3C */
    int optpos;                 /* 0x40 */
    u8 mode;                    /* 0x44 */
    u8 pad45[11];
} EgoChrPos2Local;

typedef struct EgoChrDrawLocal {
    EgoNode node;               /* 0x00 */
    void *object;               /* 0x1C */
    int situation;              /* 0x20 */
    int flags;                  /* 0x24 */
} EgoChrDrawLocal;

typedef struct EgoChrDrawInitLocal {
    EgoChrDrawLocal *draw;
    EgoNode *parent;
    void *object;
    int situation;
} EgoChrDrawInitLocal;

#if defined(__R5900__)
typedef char LeapingSwingSceneLayout[
    offsetof(LeapingSwingDelayWork, state) == 0x18 &&
    offsetof(LeapingSwingDelayWork, timer) == 0x3C &&
    offsetof(LeapingSwingScene, state) == 0x18 &&
    offsetof(LeapingSwingScene, counter28) == 0x28 &&
    offsetof(LeapingSwingScene, node) == 0x30 &&
    offsetof(LeapingSwingScene, sub40) == 0x40 &&
    offsetof(EgoChrPos2Local, off_y_zero) == 0x34 &&
    offsetof(EgoChrPos2Local, mode) == 0x44 &&
    sizeof(EgoChrPos2Local) == 0x50 &&
    offsetof(EgoChrDrawLocal, object) == 0x1C &&
    offsetof(EgoChrDrawLocal, situation) == 0x20 &&
    offsetof(EgoChrDrawLocal, flags) == 0x24 &&
    sizeof(EgoChrDrawLocal) == 0x28 ? 1 : -1];
#endif

#endif /* OVL_09316_SCENE_H */
