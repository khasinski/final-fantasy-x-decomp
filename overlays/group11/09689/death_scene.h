#ifndef OVL_09689_DEATH_SCENE_H
#define OVL_09689_DEATH_SCENE_H

#include "effect_character.h"
#include "ego_init.h"

/* The parts of the boss death scene. Every part starts with the task that updates it. */

/* Particles that fly from one body part. */
typedef struct {
    EgoTask task;
    u32 state;
    int timer;
    float fallSpeed, fallAcceleration;
    float originX, originZ;     /* the position shakes around this point */
    EgoVec position;            /* 0x30 */
    EgoVec scale;               /* 0x60 */
    u8 pad90[0x30];
    EgoStdMat transform;        /* 0xC0 */
    u8 sprites[0xE90];          /* 0x210 */
    EgoChr *source;               /* 0x10A0 */
    u8 pad10A4[0x0C];
} DeathSubpart;

/* The body in the middle of its four parts. */
typedef struct {
    EgoTask task;
    u32 state;
    int timer;
    float fallSpeed, fallAcceleration;
    float originX, originZ;
    EgoVec position;            /* 0x30 */
    EgoIVec rotation;           /* 0x60 */
    EgoStdMat transform;        /* 0x90 */
    u8 sprites[0xE90];          /* 0x1E0 */
    EgoChr *source;               /* 0x1070 */
    u8 pad1074[0x0C];
    DeathSubpart parts[4];      /* 0x1080 */
} DeathCluster;

/* One explosion at a point near the boss. */
typedef struct {
    EgoTask task;
    u32 state;
    int timer;
    EgoStdMat transform;        /* 0x20 */
    EgoVec position;            /* 0x170 */
    EgoVec scale;               /* 0x1A0 */
    EgoNdPart particle;         /* 0x1D0 */
} DeathBurst;

typedef struct {
    float position[4];
    EgoTask task;
    u32 state;
    int timer, count;
    EgoChr *source;
    u8 pad38[8];
    DeathBurst bursts[2];       /* 0x40 */
} DeathBurstSpawner;

/* Plays the last motion of the boss. */
typedef struct {
    EgoTask task;
    u32 state;
    int timer;
    EgoChr *character;
    u8 pad24[0x0C];
} DeathMotion;

/* Full-screen flash. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 color;            /* 0x20 */
    EgoFloat4 targetColor;      /* 0x30 */
    u8 pad40[0x20];
} DeathFlash;

typedef struct {
    EgoTask task;
    u32 state;
    int timer;
    DeathBurstSpawner spawner;  /* 0x20 */
    DeathMotion motion;         /* 0x600 */
    DeathCluster cluster;       /* 0x630 */
    EgoChr characters[5];       /* 0x5970 the body and its four parts */
    u8 pad5C90[0xF0];
    EgoVec blastPosition;       /* 0x5D80 */
    EgoVec blastScale;          /* 0x5DB0 */
    u8 pad5DE0[0x3F0];
    EgoStdMat blastTransform;   /* 0x61D0 */
    u8 pad6320[0x100];
    EgoNdPart blast;            /* 0x6420 */
    u8 pad6520[0x150];
    DeathFlash flash;           /* 0x6670 */
    EgoSe sound;                /* 0x66D0 */
} DeathScene;

#if defined(__R5900__)
typedef char DeathSceneLayout[
    offsetof(DeathSubpart, source) == 0x10A0 && sizeof(DeathSubpart) == 0x10B0 &&
    offsetof(DeathCluster, source) == 0x1070 && offsetof(DeathCluster, parts) == 0x1080 &&
    offsetof(DeathBurst, particle) == 0x1D0 && sizeof(DeathBurst) == 0x2D0 &&
    offsetof(DeathBurstSpawner, bursts) == 0x40 && offsetof(DeathScene, characters) == 0x5970 &&
    offsetof(DeathScene, blastTransform) == 0x61D0 && offsetof(DeathScene, sound) == 0x66D0 ? 1 : -1];
#endif

#endif
