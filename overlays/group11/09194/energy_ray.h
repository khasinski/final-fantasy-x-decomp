#ifndef FFX_09194_ENERGY_RAY_H
#define FFX_09194_ENERGY_RAY_H

#include "p6_overlay.h"
#include "effect_character.h"
#include "trail_effect.h"
#include "types/VecNode5008.h"

/* The constructor uses opaque buffer and matrix pointers. The update and
 * draw callbacks view this same layout through TrailAttachment. */
typedef struct {
    EgoNode node;
    void *buf;
    s16 max;
    u16 stride, head, count, tail;
    u8 pad2A[6];
    float samples[10][4];
    float direction[4];
    void *root;
    void *tip;
    float elapsedSquared;
    float elapsed;
    u16 sampleCount, recording;
    EgoChr *character;
    u32 mode;
    s32 hit;
    MdcHdr *collision;
} EgoLzrMv;

/* The damage task uses the sample array and gap opacity by offset, also in
 * 09647. The motion task acts on the same emitter and strip objects. */
typedef struct {
    float points[64][4];
    EgoTask damageTask;         /* 0x400 */
    EgoTask motionTask;         /* 0x418 */
    EgoLzrMv emitter;
    u8 pad534[0x0C];
    union {
        TrailEffect effect;
        u8 storage[0x960];
    } strip;
    VecNode5008 fEA0[10];
    EgoStdMat f1080[10];
    EgoNdPart f1DA0[10];
    VecNode5008 f27A0[10];
    EgoVec scale;
    EgoIVec rotation;
    EgoStdMat transform[2];
    s32 rotationStep[3];
    s32 f2C8C;
    s32 motionState;
    s32 f2C94;
    float f2C98;
    float f2C9C;
    float fadeTime;
} EnergyRayBeam;

typedef struct {
    EgoNode node;
    u8 pad1C[0x1C];
    s32 angle;
    u8 pad3C[8];
    float f44, f48, f4C;
    u8 pad50;
    u8 enabled;
    u8 pad52[14];
} EnergyRayLook;

typedef struct EnergyRayScene {
    EgoTask task;
    float time;
    u8 state;
    u8 pad1D[3];
    EnergyRayLook look;
    EnergyRayLook look80;
    EgoVec sclE0;
    EgoIVec rot110;
    EgoStdMat mat140;
    EgoNdPart part290;
    EgoVec scl390;
    EgoStdMat mat3C0;
    EgoNdPart part510;
    EgoFloat4 velocity;
    EnergyRayBeam beam;
} EnergyRayScene;

#if defined(_R5900) || defined(__R5900__)
typedef char EnergyRayLayout[
    sizeof(EgoLzrMv) == sizeof(TrailAttachment) &&
    offsetof(EgoLzrMv, root) == offsetof(TrailAttachment, root) &&
    offsetof(EgoLzrMv, collision) == offsetof(TrailAttachment, collision) &&
    offsetof(EnergyRayScene, velocity) == 0x610 &&
    offsetof(EnergyRayScene, beam) == 0x620 &&
    offsetof(EnergyRayBeam, emitter) == 0x430 &&
    offsetof(EnergyRayBeam, emitter.samples) == 0x460 &&
    offsetof(EnergyRayBeam, strip) == 0x540 &&
    offsetof(EnergyRayBeam, strip.effect.gapOpacity) == 0xE78 &&
    offsetof(EnergyRayBeam, fEA0) == 0xEA0 &&
    offsetof(EnergyRayBeam, f1080) == 0x1080 &&
    offsetof(EnergyRayBeam, f1DA0) == 0x1DA0 &&
    offsetof(EnergyRayBeam, f27A0) == 0x27A0 &&
    offsetof(EnergyRayBeam, rotationStep) == 0x2C80 &&
    offsetof(EnergyRayBeam, fadeTime) == 0x2CA0 ? 1 : -1];
#endif

void energy_ray_scene_start(EnergyRayScene *);
void energy_ray_scene_task(EgoTaskCall *);
void energy_ray_camera_task(EgoTaskCall *);

#endif
