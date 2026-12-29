#ifndef OVL_09317_SCENE_H
#define OVL_09317_SCENE_H

#include "shared/ego/character/chrs.h"
#include "shared/ego/effect_scheduler.h"

typedef struct DoubleReaperDelayWork {
    EgoTask task;               /* 0x00 */
    unsigned int state;         /* 0x18 */
    u8 pad1C[0x20];             /* 0x1C */
    int timer;                  /* 0x3C */
} DoubleReaperDelayWork;

typedef struct DoubleReaperHitBurst {
    EgoTask task;               /* 0x00 */
    int state;                  /* 0x18 */
    u8 pad1C[0x10];             /* 0x1C */
    int timer;                  /* 0x2C */
    int targetCount;            /* 0x30 */
    EgoChr *chr;                /* 0x34 */
    EgoSe se;                   /* 0x38 (se.volumeScale at 0x60) */
    EgoVec pos;                 /* 0x70 (pos.v at 0x90) */
} DoubleReaperHitBurst;

typedef struct DoubleReaperSlashWork {
    EgoTask task;               /* 0x00 */
    u32 state;                  /* 0x18 */
    char pad1C[0x0C];           /* 0x1C */
    int counter28;              /* 0x28 */
    int counter2C;              /* 0x2C */
    int count;                  /* 0x30 */
    EgoChr **nodes;             /* 0x34 */
} DoubleReaperSlashWork;

typedef struct DoubleReaperScene {
    EgoTask task;               /* 0x000 */
    u32 state;                  /* 0x018 */
    u8 rest[16];                /* 0x01C */
    u32 frame;                  /* 0x02C */
    int count;                  /* 0x030 */
    u8 align[12];               /* 0x034 */
    DoubleReaperHitBurst children[3]; /* 0x040 */
    EgoChr *selected[16];       /* 0x220 */
    u8 follow[1];               /* 0x260 */
} DoubleReaperScene;

/* EgdBlurNode.flags */
enum { EGD_BLUR_ACTIVE = 1, EGD_BLUR_FREE_AT_END = 2 };

/* A blur of the screen that comes, stays and goes. */
typedef struct EgdBlurNode {
    EgoNode node;               /* 0x00 */
    float inFrames;             /* 0x1C */
    float outFrames;            /* 0x20 */
    s16 holdLeft;             /* 0x24 */
    s16 inLeft;               /* 0x26 */
    s16 outLeft;              /* 0x28 */
    u8 alpha;                /* 0x2A */
    u8 flags;                   /* 0x2B */
    float zoom;                 /* 0x2C */
} EgdBlurNode;

#if defined(__R5900__)
typedef char DoubleReaperSceneLayout[
    offsetof(DoubleReaperDelayWork, state) == 0x18 &&
    offsetof(DoubleReaperDelayWork, timer) == 0x3C &&
    offsetof(DoubleReaperHitBurst, timer) == 0x2C &&
    offsetof(DoubleReaperHitBurst, chr) == 0x34 &&
    offsetof(DoubleReaperHitBurst, se) == 0x38 &&
    offsetof(DoubleReaperHitBurst, se.volumeScale) == 0x60 &&
    offsetof(DoubleReaperHitBurst, pos) == 0x70 &&
    offsetof(DoubleReaperHitBurst, pos.v) == 0x90 &&
    sizeof(DoubleReaperHitBurst) == 0xA0 &&
    offsetof(DoubleReaperSlashWork, count) == 0x30 &&
    offsetof(DoubleReaperSlashWork, nodes) == 0x34 &&
    offsetof(DoubleReaperScene, frame) == 0x02C &&
    offsetof(DoubleReaperScene, children) == 0x040 &&
    offsetof(DoubleReaperScene, selected) == 0x220 &&
    offsetof(DoubleReaperScene, follow) == 0x260 &&
    offsetof(EgdBlurNode, inFrames) == 0x1C &&
    offsetof(EgdBlurNode, holdLeft) == 0x24 &&
    offsetof(EgdBlurNode, flags) == 0x2B &&
    offsetof(EgdBlurNode, zoom) == 0x2C ? 1 : -1];
#endif

#endif /* OVL_09317_SCENE_H */
