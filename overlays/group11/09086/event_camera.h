#ifndef FFX_ANIMA_EVENT_CAMERA_H
#define FFX_ANIMA_EVENT_CAMERA_H

#include "ego_cam_mat.h"
#include "blur_node.h"
#include "model_light_fade.h"

typedef struct AnimaEventCamera {
    EgoTask task;
    float elapsed, phaseTime;
    u32 frames;                   /* 0x020 */
    float shakeScale;
    float weight;
    u8 pad2C[4];
    EgoStdMat target;             /* 0x030 */
    EgoStdMat eye;                /* 0x180 */
    EgoIVec rotation;             /* 0x2D0 */
    EgoIVec rotationStep;
    EgoVec eyeOffset;             /* 0x330 */
    EgoVec targetOffset;          /* 0x360 */
    EgoNode blur;                 /* 0x390 EgdBlur */
    u8 blurAlpha;
    u8 pad3AD[3];
    float blurZoom;
    s32 bufferOffset;
} AnimaEventCamera;

extern EgoCamMat g_camera_mat;
extern ModelLight g_bg_light;
extern BlurNode g_screen_blur;

#if defined(__R5900__)
typedef char AnimaEventCameraLayout[
    offsetof(AnimaEventCamera, target) == 0x30 &&
    offsetof(AnimaEventCamera, eye) == 0x180 &&
    offsetof(AnimaEventCamera, eyeOffset) == 0x330 &&
    offsetof(AnimaEventCamera, targetOffset) == 0x360 &&
    offsetof(AnimaEventCamera, blurAlpha) == 0x3AC &&
    sizeof(AnimaEventCamera) == 0x3C0 ? 1 : -1];
#endif

#endif
