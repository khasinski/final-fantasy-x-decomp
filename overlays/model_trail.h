#ifndef FFX_MODEL_TRAIL_H
#define FFX_MODEL_TRAIL_H

#include "blur_track.h"
#include "color_track.h"
#include "p8_effects.h"
#include "particle_shake.h"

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
    s32 state;                  /* the lit descent of 09631 counts the frames until the next pass of its light here */
    s32 fadeFrames;
    s32 enabled;
    s32 finished;               /* the script has ended */
} ModelTrailSet;

typedef struct {
    s32 current[4], start[4], end[4];
    s32 duration, remaining;
} ModelColorFade;

typedef struct {
    u8 pad00[0x60];
    float scale[3];
    u8 pad6C[4];
    u16 channels[4];            /* 0x70; color, 4.12 */
    u8 pad78[0x48];
    float rotation[4], position[4];
    u8 padE0[0x50];
} FadeActor;

/* 09212 and 09643 share the larger scene. 09631 packs both regions earlier. */
typedef struct {
    FadeActor actors[8];
    u8 pad980[0x40];
    float model[4][4], lightColors[4][4], lightPositions[4][4];
    u8 padA80[0x20];
    float angles[4], position[4], origin[4], padAD0[4], velocity[4], target[4];
    u8 padB00[0x400];
    ModelTrailSet set;
} FadeScene;

typedef struct {
    FadeActor actors[8];
    float model[4][4], lightColors[4][4], lightPositions[4][4];
    float angles[4], position[4], origin[4], padA70[4], velocity[4], target[4];
    ColorTrack introFlash;      /* 0xAA0 */
    u8 padB40[0xA0];
    BlurTrack ascentBlur;       /* 0xBE0 */
    BlurTrack landingBlur;      /* 0xBFC */
    ParticleShake shake;        /* 0xC18 */
    u8 padC48[0x38];
    P8Fade fade;                /* 0xC80 */
    u8 padCC0[0x180];
    ModelColorFade backColor;   /* 0xE40 */
    u8 padE78[8];
    ModelTrailSet set;
} CompactFadeScene;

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
