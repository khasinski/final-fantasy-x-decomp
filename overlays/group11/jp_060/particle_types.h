#ifndef FFX_JP_060_EARLY_PART_H
#define FFX_JP_060_EARLY_PART_H

#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_step.h"
#include "shared/ego/effect_scheduler.h"

/* This earlier node has no colour fade or delay. The particle starts
 * at 0x40, with its callback table immediately after the slot. */
typedef struct {
    EgoNode node;
    EgoFloat4 scale;
    EgoStdMat *transform;
    HeapMgr *heap;
    /* This overlay expects the pose at slot + 0x50, one vector later
     * than the resident particle runtime in the retail executable. */
    union {
        Slot80 slot;
        struct {
            u8 pad[0x50];
            ParticlePose pose;
        } early;
    } particle;
    PartCallback *partCallbacks;
    void *context;
} EarlyPart;

typedef struct {
    EarlyPart *obj;
    EgoNode *parent;
    EgoStdMat *transform;
    EgoPartRes *res;
    HeapMgr *heap;
    int idx;
} EarlyPartArg;

#ifdef __R5900__
typedef char EarlyPartLayout[
    sizeof(EarlyPart) == 0xD0 && offsetof(EarlyPart, particle.slot) == 0x40 &&
    offsetof(EarlyPart, particle.early.pose) == 0x90 &&
    offsetof(EarlyPart, partCallbacks) == 0xC0 ? 1 : -1];
#endif

#endif
