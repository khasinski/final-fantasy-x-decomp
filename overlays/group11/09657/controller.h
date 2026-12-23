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

extern ActorController D_01B09BE8;
void thors_hammer_uw_caster_start(ActorController *, EgoChr *);
extern SceneController D_01B09C68;
extern TargetGroup D_01B05450;
extern ModelLight D_01B06D50;
extern EgoChr D_01B070B0;

#endif
