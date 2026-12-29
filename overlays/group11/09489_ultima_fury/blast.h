#ifndef OVL_09489_ULTIMA_FURY_BLAST_H
#define OVL_09489_ULTIMA_FURY_BLAST_H

#include "shared/ego/character/tgts.h"

/* Explosion of one hit; `state` 255 means that the slot is free. */
typedef struct UltimaFuryBlast {
    EgoTask task;
    u8 pad018[8];
    EgoNdPart part;             /* 0x020 */
    EgoVec position;            /* 0x120 */
    EgoVec scale;               /* 0x150 */
    EgoStdMat transform;        /* 0x180 */
    float size;                 /* 0x2D0 */
    int w2D4;
    int timer;                  /* 0x2D8 */
    int state;                  /* 0x2DC */
    EgoTgts *targets;           /* 0x2E0 */
    EgoSe se;                   /* 0x2E4 */
} UltimaFuryBlast;

/* Task of the scene: up to six blasts at once. */
typedef struct UltimaFuryScene {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int frame;                  /* 0x01C */
    int delay;                  /* 0x020 frames until the next blast */
    int remaining;              /* 0x024 */
    int emitted;                /* 0x028 */
    u8 pad02C[4];
    UltimaFuryBlast blasts[6];  /* 0x030 */
    u16 hidden[32];             /* 0x12F0 bystanders that the scene made transparent */
    u16 hiddenCount;            /* 0x1330 */
} UltimaFuryScene;

#if defined(__R5900__)
typedef char UltimaFuryBlastLayout[
    offsetof(UltimaFuryBlast, size) == 0x2D0 && offsetof(UltimaFuryBlast, se) == 0x2E4 &&
    sizeof(UltimaFuryBlast) == 0x320 &&
    offsetof(UltimaFuryScene, hidden) == 0x12F0 ? 1 : -1];
#endif

extern void ultima_fury_blast_task(EgoTaskCall *);
extern void ultima_fury_blast_start(UltimaFuryBlast *, EgoTgts *, EgoFloat4 *, int, float);
extern void EgoSe_detach_thunk(void *);
extern void EgoSe_free_thunk(void *);

static __inline__ void ego_se_detach_thunk(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_detach_thunk(&m);
}

static __inline__ void ego_se_free_thunk(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_free_thunk(&m);
}

#endif
