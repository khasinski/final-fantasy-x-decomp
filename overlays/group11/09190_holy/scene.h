#ifndef FFX_09190_SCENE_H
#define FFX_09190_SCENE_H

#include "shared/ego/character/character_group.h"
#include "shared/ego/paired_effects.h"
#include "shared/particle/particle_tracker.h"

/* This EgoTgts variant keeps a pointer to the primary target ahead of the count.
 * It visits the linked targets returned by MsGetTargetLinkList. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoChrSlot slots[8];         /* 0x020 */
    EgoChrSlot *primary;         /* 0x520 */
    int count;
    u8 *ids;
    int context;
    int sourceId;
    u8 flags;
} HolyTargets;

typedef struct {
    HolyTargets *group;
    EgoNode *parent;
    int sourceId;
    int context;
    u8 flags;
} HolyTargetsInit;

void EgoTgts_init_link_list(HolyTargetsInit *);

typedef struct {
    ParticleNode *emitter;
    int result;
} HolyPathQuery;

/* The scene launches eight tasks, one per bolt. Each has a separate path pool. */
typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x10];
    int frame;
    EgoIVec rotation;           /* 0x030 */
    EgoVec hitPosition;         /* 0x060 */
    EgoVec scale;               /* 0x090 */
    EgoNdPart particle;         /* 0x0C0 */
    EgoStdMat transform;        /* 0x1C0 */
    u8 pool[0xC60];             /* 0x310 KeThResHd_Init(..., 1, 64) */
    PairOrigin target;          /* 0xF70 */
    ParticleNode emitter;       /* 0xFC0 */
} HolyBolt;

#if defined(__R5900__)
typedef char HolySceneLayout[
    sizeof(HolyTargetsInit) == 0x14 && offsetof(HolyTargetsInit, flags) == 0x10 &&
    sizeof(HolyTargets) == 0x540 &&
    offsetof(HolyTargets, slots) == 0x20 &&
    offsetof(HolyTargets, primary) == 0x520 &&
    offsetof(HolyTargets, count) == 0x524 &&
    offsetof(HolyTargets, flags) == 0x534 &&
    sizeof(HolyPathQuery) == 8 && offsetof(HolyPathQuery, result) == 4 &&
    sizeof(HolyBolt) == 0x1020 &&
    offsetof(HolyBolt, rotation) == 0x30 &&
    offsetof(HolyBolt, transform) == 0x1C0 &&
    offsetof(HolyBolt, pool) == 0x310 &&
    offsetof(HolyBolt, target) == 0xF70 &&
    offsetof(HolyBolt, emitter) == 0xFC0 ? 1 : -1];
#endif

#endif
