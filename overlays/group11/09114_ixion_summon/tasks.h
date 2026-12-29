#ifndef FFX_IXION_TASKS_H
#define FFX_IXION_TASKS_H

#include "shared/ego/ego.h"

typedef struct {
    EgoTask task;
    u32 state;
    float offset;
    u8 pad20[0x14];
    s32 totalFrames;
    s32 stateFrames;
    u32 angularStep;
} IxionCamera;

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[4];
    float zStep;
    float yStep;
    u8 pad28[4];
    u32 totalFrames;
    s32 stateFrames;
} IxionAction;

/* The action task signals the camera by writing its state at 0x01B0ACC0. */
typedef struct {
    IxionCamera camera; /* 0x01B0ACA8 */
    IxionAction action; /* 0x01B0ACE8 */
} IxionScene;

#if defined(__R5900__)
typedef char IxionSceneLayout[
    offsetof(IxionScene, action) == 0x40 &&
    offsetof(IxionCamera, state) == 0x18 &&
    offsetof(IxionCamera, totalFrames) == 0x34 &&
    offsetof(IxionAction, totalFrames) == 0x2C ? 1 : -1];
#endif

extern IxionScene g_ixion_scene;

#endif
