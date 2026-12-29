#ifndef OVL_09245_SCENE_H
#define OVL_09245_SCENE_H

#include "shared/ego/character/chrs.h"
#include "shared/ego/objects.h"

typedef struct HeaveTaskTagSlot {
    EgoTaskTag tag;             /* 0x00 */
    u32 visitMark;              /* 0x14 */
    EgoNode sceneRoot;          /* 0x18: g_scene_root at g_task_tag + 0x18 */
} HeaveTaskTagSlot;

typedef struct HeaveLaunchWork {
    EgoTask task;               /* 0x00 */
    u32 state;                  /* 0x18 */
    EgoChr *target;             /* 0x1C */
    EgoChr *caster;             /* 0x20 */
    EgoChrs *targets;           /* 0x24 */
    float speed;                /* 0x28 up, negative while it falls */
    float impactY;              /* 0x2C height where the head hits the ground */
    float turnStep;             /* 0x30 */
    float turnLeft;             /* 0x34 1 = upright, 0 = upside down */
    float groundY;              /* 0x38 height before the launch */
    u8 pad3C[0x08];             /* 0x3C */
    int timer;                  /* 0x44 */
    u8 pad48[0x04];             /* 0x48 */
    EgoSe se;                   /* 0x4C */
} HeaveLaunchWork;

typedef struct HeaveDelayWork {
    EgoTask task;               /* 0x00 */
    unsigned int state;         /* 0x18 */
    u8 pad1C[0x24];             /* 0x1C */
    int timer;                  /* 0x40 */
} HeaveDelayWork;

typedef struct HeaveScene {
    EgoTask task;               /* 0x00 */
    u32 state;                  /* 0x18 */
    EgoChr *target;             /* 0x1C */
    u8 pad20[0x10];             /* 0x20 */
    s32 timer;                  /* 0x30 */
    u8 pad34[0x0C];             /* 0x34 */
    EgoIVec rot;                /* 0x40 */
    u8 sub70[0x10];             /* 0x70 */
} HeaveScene;

#if defined(__R5900__)
typedef char HeaveSceneLayout[
    offsetof(HeaveTaskTagSlot, sceneRoot) == 0x18 &&
    offsetof(HeaveLaunchWork, state) == 0x18 &&
    offsetof(HeaveLaunchWork, target) == 0x1C &&
    offsetof(HeaveLaunchWork, caster) == 0x20 &&
    offsetof(HeaveLaunchWork, targets) == 0x24 &&
    offsetof(HeaveLaunchWork, speed) == 0x28 &&
    offsetof(HeaveLaunchWork, timer) == 0x44 &&
    offsetof(HeaveLaunchWork, se) == 0x4C &&
    offsetof(HeaveDelayWork, state) == 0x18 &&
    offsetof(HeaveDelayWork, timer) == 0x40 &&
    offsetof(HeaveScene, state) == 0x18 &&
    offsetof(HeaveScene, target) == 0x1C &&
    offsetof(HeaveScene, timer) == 0x30 &&
    offsetof(HeaveScene, rot) == 0x40 &&
    offsetof(HeaveScene, sub70) == 0x70 ? 1 : -1];
#endif

void effect_clear_screen_offset(void *arg);

#endif /* OVL_09245_SCENE_H */
