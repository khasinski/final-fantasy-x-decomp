#ifndef FFX_EGO_SHAKE_VISIT_H
#define FFX_EGO_SHAKE_VISIT_H

#include "shared/ego/ego.h"

typedef struct EgoShakeVisit EgoShakeVisit;
typedef struct EgoShakeNode EgoShakeNode;

struct EgoShakeNode {
    EgoClass *klass;  /* 0x00 */
    u8 pad04[0x04]; /* 0x04 */
    EgoShakeNode *next; /* 0x08 */
    u8 pad0C[0x04]; /* 0x0C */
    EgoShakeNode *first;/* 0x10 */
    u8 pad14[0x06]; /* 0x14 */
    u8 mark;        /* 0x1A */
    u8 pad1B;       /* 0x1B */
    float xBase;          /* 0x1C */
    float xRange;         /* 0x20 */
    float yBase;          /* 0x24 */
    float yRange;         /* 0x28 */
    float framesLeft;     /* 0x2C */
    float frames;         /* 0x30 */
    float strength;       /* 0x34 */
    float startStrength;  /* 0x38 */
    float strengthChange; /* 0x3C */
    u8 flags;       /* 0x40 */
};

struct EgoShakeVisit {
    EgoShakeNode *node;
    u8 done;
    u8 mark;
};

#endif /* FFX_EGO_SHAKE_VISIT_H */
