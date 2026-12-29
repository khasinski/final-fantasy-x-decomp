#ifndef OVL_09247_SCENE_H
#define OVL_09247_SCENE_H

#include "particle_node.h"
#include "shared/ego/character/chrs.h"
#include "shared/ego/objects.h"

typedef struct MeteorDecalWork {
    EgoTask task;               /* 0x00 */
    u32 state;                  /* 0x18 */
    u8 pad1C[0x24];             /* 0x1C */
    s32 timer;                  /* 0x40 */
} MeteorDecalWork;

typedef struct MeteorCasterMotion {
    EgoTask task;               /* 0x00 */
    EgoChr *chr;                /* 0x18 */
    int done;                   /* 0x1C */
    u8 pad20[0x08];             /* 0x20 */
} MeteorCasterMotion;

typedef struct MeteorRock {
    EgoTask task;               /* 0x000 */
    u8 pad018[8];
    EgoVec fallPosition;       /* 0x020 (v at 0x040..0x04C) */
    EgoVec groundPosition;     /* 0x050 (v at 0x070..0x07C) */
    EgoVec scale;              /* 0x080 (v at 0x0A0..0x0AC) */
    EgoIVec rotation;           /* 0x0B0 (v at 0x0D0..0x0DC) */
    EgoStdMat transform;          /* 0x0E0 */
    EgoStdMat groundTransform;    /* 0x230 */
    EgoNdPart particle;           /* 0x380 */
    EgoChr **targets;           /* 0x480 */
    float groundY;            /* 0x484 */
    float size;               /* 0x488 */
    u8 pad48C[8];
    float fallSpeed;          /* 0x494 */
    u8 pad498[8];
    s32 timer;                  /* 0x4A0 */
    u8 pad4A4[4];
    s32 targetCount;            /* 0x4A8 */
    s32 state;                  /* 0x4AC */
} MeteorRock;

typedef struct MeteorScene {
    EgoTask task;               /* 0x000 */
    u32 state;                  /* 0x018 */
    u8 pad01C[12];
    s32 remaining;              /* 0x028 */
    s32 frame;                  /* 0x02C */
    u8 pad030[4];
    s32 delay;                  /* 0x034 */
    u8 pad038[8];
    float center[4];            /* 0x040 */
    EgoChr *selected[3];        /* 0x050 */
    int count;                  /* 0x05C */
    EffectNode particle;        /* 0x060 */
    EgoIVec rotation;           /* 0x170 */
    EgoSe sound;                /* 0x1A0 */
    MeteorCasterMotion actorMotionTask; /* 0x1D8 */
    u8 effect[0x1C0];           /* 0x200: meteor_decal_init reads the matrix at +0x180 */
} MeteorScene;

typedef struct EgoChrDrawNode {
    EgoNode node;               /* 0x00 */
    EgoChr *caster;             /* 0x1C */
    EgoChrs *group;             /* 0x20 */
    s32 situation;              /* 0x24 */
    int flags;                  /* 0x28 */
} EgoChrDrawNode;

#if defined(__R5900__)
typedef char MeteorSceneLayout[
    offsetof(MeteorDecalWork, state) == 0x18 &&
    offsetof(MeteorDecalWork, timer) == 0x40 &&
    offsetof(MeteorCasterMotion, chr) == 0x18 &&
    offsetof(MeteorCasterMotion, done) == 0x1C &&
    sizeof(MeteorCasterMotion) == 0x28 &&
    offsetof(MeteorRock, fallPosition) == 0x020 &&
    offsetof(MeteorRock, rotation) == 0x0B0 &&
    offsetof(MeteorRock, transform) == 0x0E0 &&
    offsetof(MeteorRock, groundTransform) == 0x230 &&
    offsetof(MeteorRock, particle) == 0x380 &&
    offsetof(MeteorRock, particle.flags) == 0x468 &&
    offsetof(MeteorRock, targets) == 0x480 &&
    offsetof(MeteorRock, fallSpeed) == 0x494 &&
    offsetof(MeteorRock, timer) == 0x4A0 &&
    offsetof(MeteorRock, targetCount) == 0x4A8 &&
    offsetof(MeteorRock, state) == 0x4AC &&
    sizeof(MeteorRock) == 0x4B0 &&
    offsetof(MeteorScene, state) == 0x018 &&
    offsetof(MeteorScene, center) == 0x040 &&
    offsetof(MeteorScene, selected) == 0x050 &&
    offsetof(MeteorScene, particle) == 0x060 &&
    offsetof(MeteorScene, particle.flags) == 0x158 &&
    offsetof(MeteorScene, rotation) == 0x170 &&
    offsetof(MeteorScene, sound) == 0x1A0 &&
    offsetof(MeteorScene, actorMotionTask) == 0x1D8 &&
    offsetof(MeteorScene, effect) == 0x200 &&
    offsetof(EgoChrDrawNode, caster) == 0x1C &&
    offsetof(EgoChrDrawNode, group) == 0x20 &&
    offsetof(EgoChrDrawNode, situation) == 0x24 &&
    offsetof(EgoChrDrawNode, flags) == 0x28 ? 1 : -1];
#endif

#endif /* OVL_09247_SCENE_H */
