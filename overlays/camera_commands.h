#ifndef FFX_CAMERA_COMMANDS_H
#define FFX_CAMERA_COMMANDS_H

#include "common.h"

typedef struct {
    void *object;
    void *parent;
    float distance;
} CameraInit;

typedef struct {
    void *object;
    s32 angle;
} CameraAngle;

typedef struct {
    void *object;
    const float *position;
} CameraPosition;

/* The update callback copies the attached nodes' vectors to offsets 0x30 and 0x50. */
typedef struct {
    u8 pad00[0x128];
    void *vector30Source;
    void *vector50Source;
    u32 flags;
} CameraTargetState;

typedef struct {
    void *object;
    void *target;
} CameraTarget;

typedef struct {
    void *object;
    const float *vector;
} CameraVectorCommand;

typedef struct {
    void *object;
    float value;
} CameraValue;

typedef struct {
    void *object;
    float *vector;
    float rate;
} CameraVectorBlend;

typedef struct {
    void *object;
    float distance;
    float rate;
    u32 mode;
} CameraRange;

typedef struct {
    void *object;
    u32 shift;
    u32 set;
} CameraFlag;

/* Mode selects the camera's interpolation behavior (enum type, distinct from s32 angles). Both callbacks traverse all three axes. */
enum CameraOrbitMode {
    CAMERA_ORBIT_START = 0,
    CAMERA_ORBIT_CHANGE = 1
};

typedef struct {
    void *object;
    const s32 *angles;
    const float *rates;
    enum CameraOrbitMode mode;
} CameraAngularAxes;

typedef struct {
    void *object;
    const float *values;
    const float *rates;
    s32 mode;
} CameraLinearAxes;

#endif
