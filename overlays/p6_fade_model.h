#ifndef FFX_P6_FADE_MODEL_H
#define FFX_P6_FADE_MODEL_H

#include "common.h"

/* Shared by the model setup and fade tasks in 09622 and 09693. */
typedef struct {
    u8 pad00[0x78];
    u8 red, green, blue, alpha;
    u8 pad7C[0x1C];
    s32 offset0, offset1;
} EgoFadeDraw;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x14];
    s32 speed0, timer, speed1;
    s32 accel0, accel1;
    void *target;
    u8 pad48[8];
    EgoFadeDraw draw;
} EgoFadeModel;

typedef struct {
    void *task;
    EgoFadeModel *work;
} EgoFadeTask;

typedef struct {
    void *target;
    float x, y, z;
    s32 frames;
} EgoFadeScale;

#endif
