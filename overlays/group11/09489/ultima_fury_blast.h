#ifndef OVL_09489_ULTIMA_FURY_BLAST_H
#define OVL_09489_ULTIMA_FURY_BLAST_H

#include "ego_init.h"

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
    void *targets;              /* 0x2E0 */
    EgoSe se;                   /* 0x2E4 */
} UltimaFuryBlast;

#if defined(__R5900__)
typedef char UltimaFuryBlastLayout[
    offsetof(UltimaFuryBlast, size) == 0x2D0 && offsetof(UltimaFuryBlast, se) == 0x2E4 &&
    sizeof(UltimaFuryBlast) == 0x320 ? 1 : -1];
#endif

#endif
