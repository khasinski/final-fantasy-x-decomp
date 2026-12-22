#ifndef FFX_TRAIL_FLIGHT_H
#define FFX_TRAIL_FLIGHT_H

#include "p8_types.h"
#include "seeded_trail.h"

typedef struct {
    P8PObj moving, impact;
    float start[4], end[4];   /* 0x260 */
    float angles[4];
    u8 pad290[0x30];
    SeededTrail trail;        /* 0x2C0 */
    int remaining, duration;
    int target, unk51C;
} TrailFlight;

typedef struct {
    float lastPosition[4];
    TrailFlight items[8];
    SeededTrail trail;        /* 0x2910 */
    P8PObj *source;
    int remaining, mode;
    int count, completed, finished;
} TrailGroup;

typedef struct {
    TrailFlight items[8];
    P8PObj *source;
    int mode, count, completed, finished;
} TrailVolley;

typedef struct {
    P8PObj moving, impact;
    EffectVec position;
    union {
        EffectVec destination;
        EffectVec rebound;
    } motion;
    EffectVec angles, angularVelocity, velocity, direction;
    u8 pad2C0[0x250];
    int remaining, duration, target, unk51C;
} BounceFlight;

typedef struct {
    BounceFlight items[16];
    int delay, next, mode, count, completed, finished, unk5218;
} BounceGroup;

typedef struct {
    TrailFlight items[4];
    int count, completed, finished;
} TrailBurst;

typedef struct {
    u8 pad00[0x80];
    ShapeColor startColor, endColor;
    int delay, remaining, duration, hold;
    u8 drawArgs[2];
    u8 pad9A[0x86];
} TrailFlash;

typedef struct {
    P8PObj objects[40];
    P8Vec origin;             /* 0x2F80 */
    TrailFlash flash;         /* 0x2F90 */
    TrailGroup group;         /* 0x30B0 */
    TrailVolley volley;       /* 0x5C30 */
    BounceGroup bounce;       /* 0x8550 */
    TrailBurst burst;         /* 0xD770 */
    float yaw;                /* 0xEC00 */
    int sequenceIndex, sequenceState, sequenceDone;
} TrailScene;

#endif
