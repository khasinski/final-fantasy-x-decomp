#ifndef FFX_SCENE_CONTROLLER_STATE_H
#define FFX_SCENE_CONTROLLER_STATE_H

#include "common.h"

/* A scene signals a registered controller through its state at offset 0x18. */
typedef struct {
    u8 pad00[0x18];
    u32 state;
} SceneControllerState;

#endif
