#ifndef OVL_09641_AEROSPARK_UW_WORK_H
#define OVL_09641_AEROSPARK_UW_WORK_H

#include "shared/ego/task_and_control_init.h"

/* The work of aerospark_uw_scene_task */
typedef struct SceneWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames;            /* 0x28 */
    s32 stateFrames;            /* 0x2C */
} SceneWork;

/* The work of aerospark_uw_camera_task */
typedef struct CameraWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
} CameraWork;

extern CameraWork g_camera_task;
extern EgoTaskTag g_precam_task_tag;

extern void aerospark_uw_camera_task(EgoTaskCall *);

#endif
