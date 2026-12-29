#ifndef FFX_09657_CONTROLLER_H
#define FFX_09657_CONTROLLER_H

#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "shared/task/scene_translation.h"
#include "shared/light/model_light_fade.h"
#include "shared/ego/task_and_control_init.h"

/* Task of the camera. */
typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x18];
    int totalFrames;            /* 0x34 */
    int stateFrames;            /* 0x38 */
} SceneController;

/* Task of the caster. */
typedef struct {
    EgoTask task;
    u32 state;
    EgoChr *actor;
    u8 pad20[0x0C];
    int stateFrames;            /* 0x2C */
} ActorController;

extern ActorController g_caster_task;
void thors_hammer_uw_caster_start(ActorController *, EgoChr *);
extern SceneController g_camera_task;
extern TargetGroup g_target_group;
extern ModelLight g_bg_light;
extern EgoChr g_caster_ego_chr;

#endif
