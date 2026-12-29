#ifndef FFX_THORS_HAMMER_SCENE_H
#define FFX_THORS_HAMMER_SCENE_H

#include "shared/ego/character/target_group.h"
#include "shared/task/scene_translation.h"
#include "shared/particle/particle_tracker.h"
#include "shared/battle/effect_resource_nodes.h"

/* In 09199 the hit, caster, arc and camera tasks occupy consecutive slots
 * before the scene task. The scene signals each of them through state. */
/* The same start routine initializes both actors. For the caster the
 * argument is an EgoChr. The hit task receives a TargetGroup instead. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    void *subject;              /* 0x1C */
    u8 pad20[0x0C];
    int stateFrames;            /* 0x2C */
    int frames;
} IxionActor;

typedef struct {
    IxionActor actor;
    int pending;                /* one bit per target still falling */
    EgoSe sounds[8];            /* 0x38 */
} IxionHits;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    LinkedEffectNode *first;    /* 0x1C */
    LinkedEffectNode *second;
    ParticleNode *mainArc;      /* 0x24 */
    ParticleNode *extraArcs;
    ParticleTracker *tracker;   /* 0x2C */
    u8 pad30[0x0C];
    int frames;                 /* 0x3C */
    int timer;
} IxionArcs;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float offset, amount, rest; /* 0x1C: move or shake of the shot, see the camera tasks */
    u8 pad28[0x0C];
    u32 updateCount;            /* 0x34 */
    s32 timer;
    s32 cameraAngle;
} IxionCamera;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    u8 pad1C[0x0C];
    s32 frames;                 /* 0x28 */
    s32 timer;
} IxionScene;

typedef struct {
    IxionHits hits;             /* 0x01B09BC8 */
    IxionActor caster;         /* 0x01B09DC0 */
    u8 pad9DF4[4];
    IxionArcs arcs;             /* 0x01B09DF8 */
    u8 pad9E3C[4];
    IxionCamera camera;         /* 0x01B09E40 */
    IxionScene scene;           /* 0x01B09E80 */
} IxionTasks;

typedef struct {
    EgoVec position;            /* 0x00 */
    TargetGroup *group;         /* 0x30 */
} EgoGrpPos;

typedef struct {
    EgoChr *chr;
    int motion;
} IxionMotion;

typedef struct {
    EgoGrpPos *obj;
    EgoNode *parent;
    TargetGroup *group;
} EgoGrpPosInit;

typedef struct {
    TargetGroup *group;
    EgoFloat4 *dst;
    void *origin;
} IxionGroupCenter;

typedef struct {
    TargetGroup *group;
    float velocity;
    float gravity;
} IxionFall;

extern IxionHits g_hits_task;
extern IxionActor g_caster_task;
extern IxionArcs g_arcs_task;
extern IxionCamera g_camera_task;
extern IxionScene g_scene_task;
extern EgoGrpPos g_target_center;
extern TargetGroup g_target_group;
extern TargetDrawable g_root_mat;

void thors_hammer_arcs_start(IxionArcs *, ParticleNode *, ParticleNode *, LinkedEffectNode *, LinkedEffectNode *, ParticleTracker *);

#if defined(__R5900__)
typedef char IxionTasksLayout[
    sizeof(IxionHits) == 0x1F8 && offsetof(IxionHits, sounds) == 0x38 &&
    sizeof(IxionActor) == 0x34 && offsetof(IxionActor, subject) == 0x1C &&
    offsetof(IxionActor, stateFrames) == 0x2C &&
    sizeof(IxionArcs) == 0x44 && offsetof(IxionArcs, tracker) == 0x2C &&
    sizeof(IxionCamera) == 0x40 && offsetof(IxionCamera, cameraAngle) == 0x3C &&
    sizeof(IxionScene) == 0x30 && offsetof(IxionScene, timer) == 0x2C &&
    offsetof(IxionTasks, caster) == 0x1F8 && offsetof(IxionTasks, arcs) == 0x230 &&
    offsetof(IxionTasks, camera) == 0x278 && offsetof(IxionTasks, scene) == 0x2B8 &&
    sizeof(IxionTasks) == 0x2E8 ? 1 : -1];
typedef char IxionGroupLayout[
    sizeof(IxionMotion) == 8 && offsetof(IxionMotion, motion) == 4 &&
    sizeof(EgoGrpPos) == 0x40 && offsetof(EgoGrpPos, group) == 0x30 &&
    sizeof(EgoGrpPosInit) == 12 && offsetof(EgoGrpPosInit, group) == 8 &&
    sizeof(IxionGroupCenter) == 12 && offsetof(IxionGroupCenter, dst) == 4 &&
    sizeof(IxionFall) == 12 && offsetof(IxionFall, gravity) == 8 &&
    sizeof(Target) == 0x290 && offsetof(Target, position.v) == 0x240 &&
    offsetof(Target, rotation.v) == 0x210 && offsetof(Target, fallSpeed) == 0x280 &&
    offsetof(TargetGroup, targets) == 0xB0 && offsetof(TargetGroup, center.v) == 0x16A0 &&
    offsetof(TargetGroup, count) == 0x1710 && offsetof(TargetGroup, flags) == 0x1724 &&
    sizeof(TargetGroup) == 0x1730 ? 1 : -1];
#endif

#endif
