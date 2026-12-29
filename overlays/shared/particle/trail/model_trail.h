#ifndef FFX_MODEL_TRAIL_H
#define FFX_MODEL_TRAIL_H

#include "shared/draw/blur/blur_track.h"
#include "shared/color/color_track.h"
#include "common.h"
#include "shared/particle/particle_shake.h"
#include "shared/battle/effect_types.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) TrailPoint4;

typedef struct {
    s16 shapeOffset;
    s16 duration;
    s8 flags;
    u8 pad05[3];
} TrailFrame;

typedef struct {
    u8 pad00[6];
    s16 count;
    u8 pad08[8];
    TrailFrame frames[1];
} TrailRes;

typedef struct {
    TrailRes *res;
    int active;
    s16 frame;
    s16 timer;
    u8 pad0C[4];
    TrailPoint4 pos[128];
    union { u32 word; u8 rgba[4]; } startColor, endColor;
    float startScale, endScale, spacing;
    int head;
    int steps;
    s8 valid[128];
} ModelTrail;

typedef struct {
    ModelTrail trails[4];
    void *updateTask;
    void *drawTask;
    float yaw;
    s32 state;
    s32 fadeFrames;
    s32 enabled;
    s32 finished;
} ModelTrailSet;

typedef struct {
    s32 current[4], start[4], end[4];
    s32 duration, remaining;
} ModelColorFade;

/* A P8PObj whose vectors are plain floats: the order of the stores in the summoning scenes shows
 * that the compiler could tell them from the integers next to them, which P8Vec prevents. */
typedef struct {
    u8 pad00[0x60];
    float scale[4];         /* 0x60 */
    s16 channels[4];        /* 0x70 */
    u8 pad78[0x48];
    float rotation[4];      /* 0xC0 */
    float position[4];      /* 0xD0 */
    float offset[4];        /* 0xE0 */
    float color[4];         /* 0xF0 */
    P8PObjFn on_frame;      /* 0x100 */
    P8PObjFn on_tick;       /* 0x104 */
    ScriptSlotCallback *slotCallbacks; /* 0x108 */
    PartCallback *partCallbacks;       /* 0x10C */
    void *attachment;       /* 0x110 */
    int delay, frame, trigger;         /* 0x114 */
    int target;             /* 0x120 */
    u16 flags;              /* 0x124 */
    u8 mode;                /* 0x126 */
} __attribute__((aligned(16))) FadeActor;

/* The particle functions get it as a P8PObj, so both must agree on every host. */
typedef char FadeActorLayout[
    offsetof(FadeActor, position) == offsetof(P8PObj, trans) && offsetof(FadeActor, on_frame) == offsetof(P8PObj, on_frame) &&
    offsetof(FadeActor, mode) == offsetof(P8PObj, mode) && sizeof(FadeActor) == sizeof(P8PObj) ? 1 : -1];

/* Work area of the Bahamut summoning, shared by 09212 and 09643. 09631 packs some of the regions
 * earlier, see its scene.h. The field names are guessed from their use. */
typedef struct {
    FadeActor actors[8];               /* 0x0000 */
    u8 pad0980[0x40];
    float model[4][4];              /* 0x09C0: of Bahamut, the last row is the position */
    float lightColors[4][4];        /* 0x0A00 */
    float lightPositions[4][4];     /* 0x0A40 */
    u8 pad0A80[0x10];
    float landing[4];               /* 0x0A90 */
    float angles[4];                /* 0x0AA0 */
    float position[4];              /* 0x0AB0 */
    float origin[4];                /* 0x0AC0 */
    u8 pad0AD0[0x10];
    float velocity[4];              /* 0x0AE0: [1] is the speed of the spin or of the climb */
    float target[4];                /* 0x0AF0: [1] is the change of velocity[1] */
    ColorTrack flashes[2];          /* 0x0B00 */
    BlurTrack blurs[2];             /* 0x0C40 */
    ParticleShake shake;            /* 0x0C78 */
    u8 pad0CA8[0x258];
    ModelTrailSet set;              /* 0x0F00 */
} FadeScene;

/* Keep the stores relative to the containing scene in both layouts. */
#define INIT_TRAIL_LIGHTING(scene) { \
    SET_TRAIL_ROW((scene)->lightColors[0], 2.0f, 2.0f, 2.0f, 1.0f); \
    SET_TRAIL_ROW((scene)->lightColors[1], 0.0f, 0.0f, 0.0f, 1.0f); \
    SET_TRAIL_ROW((scene)->lightColors[2], 0.0f, 0.0f, 0.0f, 1.0f); \
    SET_TRAIL_ROW((scene)->lightColors[3], 0.0f, 0.0f, 0.0f, 1.0f); \
    SET_TRAIL_ROW((scene)->lightPositions[0], 0.0f, 0.0f, -20.0f, 20.0f); \
    SET_TRAIL_ROW((scene)->lightPositions[1], 0.0f, 0.0f, 0.0f, 1.0f); \
    SET_TRAIL_ROW((scene)->lightPositions[2], 0.0f, 0.0f, 0.0f, 1.0f); \
    SET_TRAIL_ROW((scene)->lightPositions[3], 0.0f, 0.0f, 0.0f, 1.0f); \
}

#define SET_TRAIL_ROW(row, x, y, z, w) { \
    (row)[0] = (x); (row)[1] = (y); (row)[2] = (z); (row)[3] = (w); \
}

#endif
