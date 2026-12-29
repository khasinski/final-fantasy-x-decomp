#include "camera_commands.h"
#include "shared/ego/camera/cam_type.h"

#include "shared/battle/resident_api.h"

void EgoCam_set_screen_offset(CameraPosition *a0)
{
    EgoCam *obj = a0->object;
    const float *src = a0->position;
    obj->screenOffset.x = obj->rampEnd.x = src[0];
    obj->screenOffset.y = obj->rampEnd.y = src[1];
    obj->screenOffset.z = obj->rampEnd.z = src[2];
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

void EgoCam_start_screen_offset(CameraLinearAxes *a0)
{
    ScreenOffsetRamp *obj = a0->object;
    s32 mode = a0->mode;
    s32 i;

    if (mode != 0) {
        if (mode != 1) {
            return;
        }
    } else {
        for (i = 0; i < 3; i++) {
            obj->rampLeft[i] = 1.0f;
            obj->rampRate[i] = a0->rates[i];
        }
    }

    for (i = 0; i < 3; i++) {
        float v = a0->values[i];
        obj->rampEnd[i] = v;
        obj->rampDelta[i] = obj->screenOffset[i] - v;
    }
    obj->offsetMode = a0->mode;
}

/* Returning the destination is inferred from the non-tail call to sceVu0SubVector. */
static inline float *subtract_vector(float *dst, float *a, float *b)
{
    sceVu0SubVector(dst, a, b);
    return dst;
}

void EgoCam_start_eye_ramp(CameraVectorBlend *a0)
{
    EgoCam *obj = a0->object;
    float f = a0->rate;

    obj->eyeMode = 1;
    obj->moveTime = f;
    obj->moveLeft = f;
    sceVu0CopyVector(&obj->moveEnd, a0->vector);
    subtract_vector(&obj->moveDelta.x, &obj->moveEnd.x, &obj->eye.x);
}
