#include "shared/camera/camera_commands.h"
#include "cam_type.h"

#include "shared/battle/resident_api.h"

void EgoCam_set_screen_offset(CameraPosition *msg)
{
    EgoCam *camera = msg->object;
    const float *src = msg->position;
    camera->screenOffset.x = camera->rampEnd.x = src[0];
    camera->screenOffset.y = camera->rampEnd.y = src[1];
    camera->screenOffset.z = camera->rampEnd.z = src[2];
}

/* This method iterates over the XYZ components of each vector as an array. */
typedef struct {
    u8 pad00[0xB0];
    float screenOffset[4], rampEnd[4], rampDelta[4], rampLeft[4], rampRate[4];
    u8 pad100[0x3B];
    u8 offsetMode;
} ScreenOffsetRamp;

#if defined(__R5900__)
typedef char ScreenOffsetRampLayout[
    offsetof(ScreenOffsetRamp, screenOffset) == offsetof(EgoCam, screenOffset) &&
    offsetof(ScreenOffsetRamp, rampRate) == offsetof(EgoCam, rampRate) &&
    offsetof(ScreenOffsetRamp, offsetMode) == offsetof(EgoCam, offsetMode) ? 1 : -1];
#endif

void EgoCam_start_screen_offset(CameraLinearAxes *msg)
{
    ScreenOffsetRamp *ramp = msg->object;
    s32 mode = msg->mode;
    s32 i;

    if (mode != 0) {
        if (mode != 1) {
            return;
        }
    } else {
        for (i = 0; i < 3; i++) {
            ramp->rampLeft[i] = 1.0f;
            ramp->rampRate[i] = msg->rates[i];
        }
    }

    for (i = 0; i < 3; i++) {
        float v = msg->values[i];
        ramp->rampEnd[i] = v;
        ramp->rampDelta[i] = ramp->screenOffset[i] - v;
    }
    ramp->offsetMode = msg->mode;
}

/* Returning the destination is inferred from the non-tail call to sceVu0SubVector. */
static inline float *subtract_vector(float *dst, float *a, float *b)
{
    sceVu0SubVector(dst, a, b);
    return dst;
}

void EgoCam_start_eye_ramp(CameraVectorBlend *msg)
{
    EgoCam *camera = msg->object;
    float f = msg->rate;

    camera->eyeMode = 1;
    camera->moveTime = f;
    camera->moveLeft = f;
    sceVu0CopyVector(&camera->moveEnd, msg->vector);
    subtract_vector(&camera->moveDelta.x, &camera->moveEnd.x, &camera->eye.x);
}
