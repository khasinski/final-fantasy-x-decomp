#ifndef FFX_09251_ELECTROCUTE_H
#define FFX_09251_ELECTROCUTE_H

#include "ffx/oef2.h"
#include "shared/ego/character/character_group.h"
#include "shared/ego/objects.h"
#include "shared/ego/math/chr_pos2.h"

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x10];
    s32 timer;
} ElectrocuteTask;

/* The task starts at 0x01B02370. The class descriptors follow it at
 * 0x01B023A0. The code addresses the individual objects by symbol. */
typedef struct {
    ModelLight light;             /* 0x01B009A0 */
    u8 padA54[12];
    EgoSe sound[2];               /* 0x01B00A60 */
    EgoTgts targets;              /* 0x01B00AD0 */
    EgoIVec angles[3];            /* 0x01B01010 */
    EgoChrAng casterAngles;       /* 0x01B010A0 */
    EgoChrPos2 targetPosition;    /* 0x01B010E0 */
    EgoChr caster;                /* 0x01B01130 */
    EgoVec vectors[7];            /* 0x01B011D0 */
    EgoStdMat transforms[5];      /* 0x01B01320 */
    EgoBoneMat joints[2];         /* 0x01B019B0 */
    EgoNdPart particles[7];       /* 0x01B01C70 */
    ElectrocuteTask controller;   /* 0x01B02370 */
} ElectrocuteScene;

#if defined(_R5900) || defined(__R5900__)
typedef char ElectrocuteLayout[
    sizeof(EgoTgts) == 0x540 && offsetof(EgoTgts, slots) == 0x20 &&
    sizeof(EgoTgtsInit) == 0x14 && offsetof(EgoTgtsInit, flags) == 0x10 &&
    offsetof(ElectrocuteScene, sound) == 0xC0 &&
    offsetof(ElectrocuteScene, targets) == 0x130 &&
    offsetof(ElectrocuteScene, angles) == 0x670 &&
    offsetof(ElectrocuteScene, casterAngles) == 0x700 &&
    offsetof(ElectrocuteScene, targetPosition) == 0x740 &&
    offsetof(ElectrocuteScene, caster) == 0x790 &&
    offsetof(ElectrocuteScene, vectors) == 0x830 &&
    offsetof(ElectrocuteScene, transforms) == 0x980 &&
    offsetof(ElectrocuteScene, joints) == 0x1010 &&
    offsetof(ElectrocuteScene, particles) == 0x12D0 &&
    offsetof(ElectrocuteScene, controller) == 0x19D0 &&
    sizeof(ElectrocuteScene) == 0x1A00 &&
    offsetof(ElectrocuteTask, state) == 0x18 &&
    offsetof(ElectrocuteTask, timer) == 0x2C ? 1 : -1];
#endif

#endif
