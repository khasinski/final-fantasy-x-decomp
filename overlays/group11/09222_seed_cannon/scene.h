#ifndef FFX_09222_SCENE_H
#define FFX_09222_SCENE_H

#include "shared/ego/task_and_control_init.h"
#include "shared/ego_trw_gd_hit.h"

/* State of a Seed Cannon shot (09222, 0x830 bytes). */
typedef struct {
    EgoNdPart muzzlePart;   /* 0x000 */
    EgoVec muzzlePos;       /* 0x100 */
    EgoVec muzzleScale;     /* 0x130 */
    EgoStdMat muzzleMat;    /* 0x160 */
    EgoTask task;           /* 0x2B0 */
    EgoOmd seedModel;       /* 0x2C8 */
    EgoVec seedPos;         /* 0x2F0 */
    EgoVec seedScale;       /* 0x320 */
    EgoIVec seedRot;        /* 0x350 */
    EgoIVec seedSpin;       /* 0x380 */
    EgoStdMat seedMat;      /* 0x3B0 */
    EgoTrwGdHit motion;     /* 0x500 */
    EgoFloat4 targetPos;    /* 0x550 */
    s16 state;              /* 0x560 */
    u8 pad562[0x0E];
    EgoNdPart hitPart;      /* 0x570 */
    EgoVec hitPos;          /* 0x670 */
    EgoIVec hitRot;         /* 0x6A0 */
    EgoStdMat hitMat;       /* 0x6D0 */
    float elapsed;          /* 0x820 */
    float launchSpeed;      /* 0x824 */
    u8 pad828[8];
} SeedCannonShot;

#if defined(__R5900__)
typedef char SeedCannonShotLayout[
    offsetof(SeedCannonShot, task) == 0x2B0 &&
    offsetof(SeedCannonShot, seedModel) == 0x2C8 &&
    offsetof(SeedCannonShot, seedModel.alpha) == 0x2EF &&
    offsetof(SeedCannonShot, seedPos) == 0x2F0 &&
    offsetof(SeedCannonShot, motion) == 0x500 &&
    offsetof(SeedCannonShot, targetPos) == 0x550 &&
    offsetof(SeedCannonShot, state) == 0x560 &&
    offsetof(SeedCannonShot, hitPart) == 0x570 &&
    offsetof(SeedCannonShot, elapsed) == 0x820 &&
    offsetof(SeedCannonShot, launchSpeed) == 0x824 &&
    sizeof(SeedCannonShot) == 0x830 ? 1 : -1];
#endif

#endif
