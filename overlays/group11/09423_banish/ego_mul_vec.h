#ifndef FFX_EGO_MUL_VEC_H
#define FFX_EGO_MUL_VEC_H

#include "shared/ego/effect_scheduler.h"

/* Another vector times a factor (EgoMulVec), member by member. */
typedef struct EgoMulVec {
    EgoVec base;
    EgoFloat4 factor;           /* 0x30 */
    EgoVec *source;             /* 0x40 */
    u8 pad44[0x0C];
} EgoMulVec;

typedef struct EgoMulVecInit {
    EgoMulVec *vec;
    EgoNode *parent;
    EgoVec *source;
} EgoMulVecInit;

#if defined(__R5900__)
typedef char EgoMulVecLayout[offsetof(EgoMulVec, source) == 0x40 && sizeof(EgoMulVec) == 0x50 ? 1 : -1];
#endif

extern EgoClass g_ego_mul_vec_class;

extern void EgoMulVec_init(EgoMulVecInit *init);

/* The factor starts as 1. */
static __inline__ void ego_mul_vec_init(EgoMulVec *vec, EgoNode *parent, EgoVec *source)
{
    EgoMulVecInit m;
    m.vec = vec;
    m.parent = parent;
    m.source = source;
    EgoMulVec_init(&m);
}

#endif
