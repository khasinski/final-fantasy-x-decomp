#ifndef FFX_EGO_TH_H
#define FFX_EGO_TH_H

#include "shared/ego/effect_scheduler.h"

struct ParticlePath;
struct Pool;
struct ParticlePathTiming;

/* Target of a homing path. From +0x20 it is the KeThPath record of the resident program. */
typedef struct EgoThTgt {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 pos;              /* 0x20 copied from *position; w = KeThPath.k */
    float homingRadius;         /* 0x30 */
    float homingGain;           /* 0x34 */
    float arrivalRadius;        /* 0x38 */
    EgoFloat4 *nextPath;        /* 0x3C &link->pos, or 0 */
    EgoVec *position;           /* 0x40 */
    struct EgoThTgt *link;      /* 0x44 next target, or 0 */
} EgoThTgt;                     /* 0x50 through the alignment of pos */

/* Message of EgoThTgt_init / EgoThTgt_init_with_aux. */
typedef struct {
    EgoThTgt *target;
    EgoNode *parent;
    EgoVec *position;
    EgoThTgt *link;
} EgoThTgtInit;

/* Head of the list of paths, KeThCp of the resident program. */
typedef struct {
    struct ParticlePath *head;
    u8 flags;                   /* 2 reset, 4/8/0x10/0x20 options of new paths */
    u8 pad05[0x0B];
} EgoThPaths;

/* EgoThCst.flags */
#define EGO_TH_START_PATH 1 /* start a path at the next visit */

/* Emitter of homing paths. */
typedef struct EgoThCst {
    EgoNode node;
    u32 pad1C;
    float tintR, tintG, tintB, tintA;   /* 0x20 */
    EgoThPaths paths;                   /* 0x30 */
    struct ParticlePathTiming *timing;  /* 0x40 */
    EgoVec *origin;                     /* 0x44 */
    void *transform;                    /* 0x48 EgoBoneMat or EgoStdMat; rotation node in 09190, 09217 */
    EgoThTgt *target;                   /* 0x4C */
    struct Pool *pool;                  /* 0x50 */
    u8 flags;                           /* 0x54 EGO_TH_* */
    u8 pad55[0x0B];
} EgoThCst;                             /* 0x60 */

/* Message of EgoThCst_init. */
typedef struct {
    EgoThCst *emitter;
    EgoNode *parent;
    void *target;
    void *origin;
    void *pool;
    void *config;
    void *transform;
} EgoThCstInit;

#if defined(__R5900__)
typedef char EgoThLayout[
    offsetof(EgoThTgt, pos) == 0x20 &&
    offsetof(EgoThTgt, homingRadius) == 0x30 &&
    offsetof(EgoThTgt, nextPath) == 0x3C &&
    offsetof(EgoThTgt, position) == 0x40 &&
    offsetof(EgoThTgt, link) == 0x44 &&
    sizeof(EgoThTgt) == 0x50 &&
    offsetof(EgoThCst, tintR) == 0x20 &&
    offsetof(EgoThCst, paths) == 0x30 &&
    offsetof(EgoThCst, paths.flags) == 0x34 &&
    offsetof(EgoThCst, timing) == 0x40 &&
    offsetof(EgoThCst, flags) == 0x54 &&
    sizeof(EgoThCst) == 0x60 ? 1 : -1];
#endif

#endif
