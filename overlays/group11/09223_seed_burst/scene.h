#ifndef FFX_09223_SCENE_H
#define FFX_09223_SCENE_H

#include "shared/ego/task_and_control_init.h"

/* One launched seed of Seed Burst (09223). */
typedef struct {
    EgoTask task;               /* 0x000 */
    float elapsed;              /* 0x018 */
    s16 state;                  /* 0x01C */
    s16 isFinal;                /* 0x01E */
    u8 pad020[0x30];
    EgoVec pos;                 /* 0x050 (v at 0x070) */
    EgoStdMat mat;              /* 0x080 */
    u8 throwNode[0x20];         /* 0x1D0 */
    float velX;                 /* 0x1F0 */
    float velY;                 /* 0x1F4 */
    float velZ;                 /* 0x1F8 */
    u8 pad1FC[0x14];
    EgoFloat4 targetPos;        /* 0x210 */
    EgoNdPart hitPart;          /* 0x220 */
    EgoVec hitPos;              /* 0x320 (v at 0x340) */
    EgoStdMat hitMat;           /* 0x350 */
} SeedBurstSeed;

/* Volley state of Seed Burst (09223). */
typedef struct {
    EgoTask task;               /* 0x000 */
    float elapsed;              /* 0x018 */
    float nextFireTime;         /* 0x01C */
    u16 firedCount;             /* 0x020 */
    u8 pad22[0x0E];
    EgoNdPart muzzleParts[8];   /* 0x030 */
    EgoVec pos;                 /* 0x830 (.v at 0x850) */
    EgoVec scl;                 /* 0x860 */
    EgoStdMat mat;              /* 0x890 */
    EgoFloat4 targetPos;        /* 0x9E0 */
    SeedBurstSeed seeds[8];     /* 0x9F0 */
} SeedBurstVolley;

#if defined(__R5900__)
typedef char SeedBurstVolleyLayout[
    offsetof(SeedBurstSeed, pos) == 0x050 &&
    offsetof(SeedBurstSeed, velX) == 0x1F0 &&
    offsetof(SeedBurstSeed, targetPos) == 0x210 &&
    offsetof(SeedBurstSeed, hitPart) == 0x220 &&
    offsetof(SeedBurstSeed, hitPos) == 0x320 &&
    offsetof(SeedBurstSeed, hitMat) == 0x350 &&
    sizeof(SeedBurstSeed) == 0x4A0 &&
    offsetof(SeedBurstVolley, muzzleParts) == 0x030 &&
    offsetof(SeedBurstVolley, pos) == 0x830 &&
    offsetof(SeedBurstVolley, pos.v) == 0x850 &&
    offsetof(SeedBurstVolley, mat) == 0x890 &&
    offsetof(SeedBurstVolley, targetPos) == 0x9E0 &&
    offsetof(SeedBurstVolley, seeds) == 0x9F0 ? 1 : -1];
#endif

#endif
