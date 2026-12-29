#ifndef FFX_EGO_TH_CST_H
#define FFX_EGO_TH_CST_H

#include "shared/particle/particle_node_init.h"
#include "shared/ego/node/node.h"

typedef struct {
    ParticleNode *node;
    EgoFloat4 *position;
    EgoFloat4 *direction;
} EgoThCstAddBp;

typedef struct {
    void *paths;
    EgoFloat4 *target;
    struct ParticlePathTiming *timing;
    void *pool;
    EgoFloat4 *position;
    EgoFloat4 *direction;
} ThCpUpdate;

typedef struct {
    float v[2];
} ArcDrawScale;

#ifdef __R5900__
typedef char EgoThCstAddBpLayout[
    offsetof(EgoThCstAddBp, position) == 4 &&
    offsetof(EgoThCstAddBp, direction) == 8 &&
    sizeof(EgoThCstAddBp) == 12 && sizeof(ArcDrawScale) == 8 &&
    offsetof(ThCpUpdate, position) == 0x10 && sizeof(ThCpUpdate) == 0x18 ? 1 : -1];
#endif

extern void EgoThCst_add_bp(EgoThCstAddBp *);

#endif
