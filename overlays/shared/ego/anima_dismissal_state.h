#ifndef FFX_09354_SCENE_H
#define FFX_09354_SCENE_H

#include "task_and_control_init.h"

/* Scene controller state for dismiss_anima (09354) and 09203. */
typedef struct {
    EgoTask task;               /* 0x00 */
    unsigned int state;         /* 0x18 */
    u8 pad1C[0x0C];
    int totalFrames;            /* 0x28 */
    int stateFrames;            /* 0x2C */
} DismissAnimaState;

#if defined(__R5900__)
typedef char DismissAnimaStateLayout[
    offsetof(DismissAnimaState, state) == 0x18 &&
    offsetof(DismissAnimaState, totalFrames) == 0x28 &&
    offsetof(DismissAnimaState, stateFrames) == 0x2C ? 1 : -1];
#endif

#endif
