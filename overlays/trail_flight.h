#ifndef FFX_TRAIL_FLIGHT_H
#define FFX_TRAIL_FLIGHT_H

#include "p8_types.h"
#include "color_track.h"
#include "seeded_trail.h"

/* One thrown ball: straight flights use start and end, the falling
 * ones also the three velocity vectors. */
typedef struct TrailFlight {
    P8PObj moving, impact;
    float start[4];
    float end[4];             /* 0x270; while the ball falls: the rebound, its length in [3] */
    float angles[4];          /* 0x280 */
    float angularVelocity[4]; /* 0x290; [0] turns angles[0], [2] turns angles[1] */
    float velocity[4];        /* 0x2A0 */
    float direction[4];       /* 0x2B0; written when the ball bounces off, never read */
    SeededTrail trail;        /* 0x2C0 */
    int remaining, duration;  /* 0x510 */
    int target, index;        /* 0x518 */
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
    int remaining, duration, target, index;
} BounceFlight;

typedef struct {
    BounceFlight items[16];
    int delay, next, mode, count, completed, finished, unk5218;
} BounceGroup;

typedef struct {
    TrailFlight items[4];
    int count, completed, finished;
} TrailBurst;

typedef ColorTrack TrailFlash;  /* name that 09518 uses */

/* Targets of one step of a script of Wakka. */
typedef struct {
    s32 scriptIndex, count;
    u8 targets[32];
} FlightSlot;

typedef struct {
    P8PObj objects[40];
    P8Vec origin;             /* 0x2F80 */
    ColorTrack flash;         /* 0x2F90 */
    u8 pad3030[0x80];
    TrailGroup group;         /* 0x30B0 */
    TrailVolley volley;       /* 0x5C30 */
    BounceGroup bounce;       /* 0x8550 */
    TrailBurst burst;         /* 0xD770 */
    float yaw;                /* 0xEC00 */
    int sequenceIndex, sequenceState, sequenceDone;
} TrailScene;

#endif
