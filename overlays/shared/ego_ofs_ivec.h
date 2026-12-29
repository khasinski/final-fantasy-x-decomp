#ifndef FFX_EGO_OFS_IVEC_H
#define FFX_EGO_OFS_IVEC_H

#include "shared/ego/effect_scheduler.h"

/* Rotation of another EgoIVec node plus fixed integer angles (09306, 09307). */
typedef struct EgoOfsIVec {
    EgoIVec rotation;           /* 0x00 */
    s32 offset[3];              /* 0x30 */
    EgoIVec *source;            /* 0x3C */
} EgoOfsIVec;

typedef struct EgoOfsIVecInit {
    EgoOfsIVec *obj;
    EgoNode *parent;
    EgoIVec *source;
} EgoOfsIVecInit;

typedef struct EgoOfsIVecVisit {
    EgoOfsIVec *node;
    u8 flags;
    u8 tag;
} EgoOfsIVecVisit;

#if defined(__R5900__)
typedef char EgoOfsIVecLayout[
    offsetof(EgoOfsIVec, offset) == 0x30 &&
    offsetof(EgoOfsIVec, source) == 0x3C &&
    sizeof(EgoOfsIVec) == 0x40 ? 1 : -1];
#endif

#endif /* FFX_EGO_OFS_IVEC_H */
