#ifndef FFX_ANIMA_SCENE_H
#define FFX_ANIMA_SCENE_H

#include "shared/task/scene_translation.h"

/* Camera clocks reset together on start. Only stateTime resets on a cut. */
typedef struct {
    EgoTask task;
    float time;
    float stateTime;
} AnimaCameraTask;

/* Inset view of the summon. Both points follow the same rotating frame. */
typedef struct {
    EgoTask task;
    int timer;                     /* 0x018 */
    int state;
    int cameraId;                  /* 0x020 */
    EgoVec *eye;
    EgoVec *target;
    EgoStdMat *parent;
    SceneTranslation eyePoint;     /* 0x030 */
    SceneTranslation targetPoint;  /* 0x080 */
    EgoVec position;               /* 0x0D0 */
    EgoVec scale;                  /* 0x100 */
    EgoIVec rotation;              /* 0x130 */
    EgoStdMat frame;               /* 0x160 */
} AnimaViewport;

#if defined(__R5900__)
typedef char AnimaViewportLayout[
    sizeof(AnimaCameraTask) == 0x20 &&
    offsetof(AnimaCameraTask, time) == 0x18 &&
    offsetof(AnimaCameraTask, stateTime) == 0x1C &&
    sizeof(AnimaViewport) == 0x2B0 &&
    offsetof(AnimaViewport, cameraId) == 0x20 &&
    offsetof(AnimaViewport, eyePoint) == 0x30 &&
    offsetof(AnimaViewport, targetPoint.translation) == 0xB0 &&
    offsetof(AnimaViewport, rotation.v.y) == 0x154 &&
    offsetof(AnimaViewport, frame) == 0x160 ? 1 : -1];
#endif

#endif
