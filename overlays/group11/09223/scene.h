#ifndef FFX_09223_SCENE_H
#define FFX_09223_SCENE_H

#include "ego_init.h"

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
    u8 seeds[8][0x4A0];         /* 0x9F0 */
} SeedBurstVolley;

#if defined(__R5900__)
typedef char SeedBurstVolleyLayout[
    offsetof(SeedBurstVolley, muzzleParts) == 0x030 &&
    offsetof(SeedBurstVolley, pos) == 0x830 &&
    offsetof(SeedBurstVolley, pos.v) == 0x850 &&
    offsetof(SeedBurstVolley, mat) == 0x890 &&
    offsetof(SeedBurstVolley, targetPos) == 0x9E0 &&
    offsetof(SeedBurstVolley, seeds) == 0x9F0 ? 1 : -1];
#endif

#endif
