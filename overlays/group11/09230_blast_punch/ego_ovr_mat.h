#ifndef OVL_09230_EGO_OVR_MAT_H
#define OVL_09230_EGO_OVR_MAT_H

#include "shared/ego/effect_scheduler.h"

struct Chr;

/* Matrix that replaces the matrix of one bone and fades the alpha of one model part (class EgoOvrMat).
 * base.localMatrix and base.rot are unused; base.worldMatrix is built without a parent matrix. */
typedef struct EgoOvrMat {
    EgoStdMat base;             /* 0x000 */
    EgoFloat4 boneMtx[4];       /* 0x150 rows 0-2: bone matrix at start * 1000000; row 3: position now */
    EgoFloat4 replaceMtx[4];    /* 0x190 relative to model root, row 3 * 1000000 */
    EgoFloat4 boneOrigin;       /* 0x1D0 place of the bone at the start */
    float alphaFrom;            /* 0x1E0 */
    float alphaDelta;           /* 0x1E4 */
    float alpha;                /* 0x1E8 */
    sptr chr;                   /* 0x1EC handle, a Chr * */
    int bone;                   /* 0x1F0 */
    int relative;               /* 0x1F4 base.positionNode is an offset in bone axes */
    int modelPart;              /* 0x1F8 its alpha fades */
    int fading;                 /* 0x1FC */
    int fadeFrame;              /* 0x200 */
    int fadeFrames;             /* 0x204 */
    u8 pad208[8];
} EgoOvrMat;

typedef struct EgoOvrMatFade {
    EgoOvrMat *obj;
    float alpha;
    int frames;
} EgoOvrMatFade;

#if defined(__R5900__)
typedef char EgoOvrMatLayout[
    offsetof(EgoOvrMat, boneMtx) == 0x150 &&
    offsetof(EgoOvrMat, replaceMtx) == 0x190 &&
    offsetof(EgoOvrMat, boneOrigin) == 0x1D0 &&
    offsetof(EgoOvrMat, alphaFrom) == 0x1E0 &&
    offsetof(EgoOvrMat, chr) == 0x1EC &&
    offsetof(EgoOvrMat, fadeFrames) == 0x204 &&
    sizeof(EgoOvrMat) == 0x210 ? 1 : -1];
#endif

#endif
