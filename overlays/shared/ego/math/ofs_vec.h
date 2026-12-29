#ifndef FFX_EGO_OFS_VEC_H
#define FFX_EGO_OFS_VEC_H

#include "shared/ego/effect_scheduler.h"

/* EgoOfsVec visits the source vector before adding its local XYZ offset. */
typedef struct EgoOfsVec {
    EgoVec position;
    float offset[3];            /* 0x30 */
    EgoVec *source;             /* 0x3C */
} EgoOfsVec;

typedef struct {
    EgoOfsVec *obj;
    EgoNode *parent;
    EgoVec *source;
} EgoOfsVecInit;

typedef struct {
    EgoOfsVec *node;
    u8 done;
    u8 mark;
    u8 pad06[10];
} EgoOfsVecVisit;

#if defined(__R5900__)
typedef char EgoOfsVecLayout[
    sizeof(EgoOfsVec) == 0x40 &&
    offsetof(EgoOfsVec, offset) == 0x30 &&
    offsetof(EgoOfsVec, source) == 0x3C &&
    sizeof(EgoOfsVecInit) == 0x0C &&
    offsetof(EgoOfsVecInit, source) == 8 &&
    sizeof(EgoOfsVecVisit) == sizeof(EgoIter) &&
    offsetof(EgoOfsVecVisit, mark) == offsetof(EgoIter, mark) ? 1 : -1];
#endif

#endif
