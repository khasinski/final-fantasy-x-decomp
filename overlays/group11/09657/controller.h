#ifndef FFX_09657_CONTROLLER_H
#define FFX_09657_CONTROLLER_H

#define TARGET_GROUP_SPECIAL_CENTER
#include "target_group.h"
#include "scene_translation.h"
#include "model_light_fade.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x18];
    int totalFrames;
    int stateFrames;
} SceneController;

typedef struct {
    void *task;
    SceneController *obj;
} ControllerTask;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    EgoChr *actor;
    u8 pad20[0x0C];
    int stateFrames;
} ActorController;

typedef struct {
    void *task;
    ActorController *obj;
} ActorTask;

extern ActorController g_caster_task;
void thors_hammer_uw_caster_start(ActorController *, EgoChr *);
extern SceneController g_camera_task;
extern TargetGroup g_target_group;
extern ModelLight g_bg_light;
extern EgoChr g_caster_ego_chr;

#endif
