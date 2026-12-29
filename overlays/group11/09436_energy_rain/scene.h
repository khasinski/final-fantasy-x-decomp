#ifndef FFX_09436_SCENE_H
#define FFX_09436_SCENE_H

#include "shared/color/color_track.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "shared/particle/particle_shake.h"
#include "scene_resources.h"

/* One beam: a trail along a cubic curve, with a hit particle at its end. */
typedef struct {
    float points[4][4];         /* 0x000: control points, the last one is the end */
    P8PObj hit;                 /* 0x040 */
    u8 trail[0x228];            /* 0x170: see animated_trail_draw */
    int fadeOut;                /* 0x398: halves after the hit */
    u8 pad39C[4];
    int frames;                 /* 0x3A0: frames left on the curve */
    int duration;               /* 0x3A4 */
    u8 pad3A8[8];
} EnergyRainBeam;               /* 0x3B0 */

/* One target that the explosion throws up. */
typedef struct {
    P8Mtx start;                /* 0x00: its matrix before the explosion; the last row moves with the jump */
    P8Mtx matrix;               /* 0x40 */
    P8Vec angle;                /* 0x80 */
    P8Vec spin;                 /* 0x90: angle at the end */
    P8Vec ground;               /* 0xA0 */
    P8Vec velocity;             /* 0xB0 */
    P8Vec acceleration;         /* 0xC0 */
    int frames;                 /* 0xD0 */
    int duration;               /* 0xD4 */
    int turns;                  /* 0xD8: small enough to turn over */
    int jumps;                  /* 0xDC */
} EnergyRainTarget;             /* 0xE0 */

/* Work area of the Energy Rain scene. The field names are guessed from their use. */
typedef struct {
    P8PObj particles[11];       /* 0x0000 */
    P8Mtx casterMatrix;         /* 0x0D10: the last row is the position */
    u8 padD50[0x200];
    P8Vec casterRotation;       /* 0x0F50 */
    P8Vec casterPosition;       /* 0x0F60 */
    P8Vec origin;               /* 0x0F70: where the caster stands before the scene */
    P8Vec approachEnd;          /* 0x0F80 */
    P8Vec vaultEnd;             /* 0x0F90: on the target */
    P8Vec backflipEnd;          /* 0x0FA0 */
    P8Vec backflipRotation;     /* 0x0FB0 */
    P8Vec center;               /* 0x0FC0: of the targets, on the ground */
    P8Vec vaultStep;            /* 0x0FD0: way per frame */
    u8 padFE0[0x10];
    ColorTrack chargeFlash;     /* 0x0FF0 */
    ColorTrack explosionFlash;  /* 0x1090 */
    ParticleShake shake;        /* 0x1130 */
    P8Fade fades[3];            /* 0x1160: charge, beams, explosion */
    EnergyRainBeam beams[16];   /* 0x1220 */
    EnergyRainTarget targets[8]; /* 0x4D20 */
    P8SoundSequence chargeSound; /* 0x5420 */
    u8 pad5454[0xC];
    P8SoundSequence explosionSound; /* 0x5460 */
    u8 pad5494[0xC];
    float yaw;                  /* 0x54A0: from the caster to the closest target */
    int target;                 /* 0x54A4: the closest one */
    int approachFrames;         /* 0x54A8: frames left of each movement and their number at the start */
    int approachDuration;       /* 0x54AC */
    int vaultFrames;            /* 0x54B0 */
    int backflipFrames;         /* 0x54B4 */
    int backflipDuration;       /* 0x54B8 */
    int afterimage;             /* 0x54BC: -1 = none */
    int damageLimit;            /* 0x54C0 */
    int lowBackflipScene;       /* 0x54C4: index in g_low_backflip_scenes, -1 = none */
    int finished;               /* 0x54C8 */
} EnergyRainWork;

#if defined(__R5900__)
typedef char EnergyRainWorkLayout[
    sizeof(EnergyRainBeam) == 0x3B0 && sizeof(EnergyRainTarget) == 0xE0 &&
    offsetof(EnergyRainWork, beams) == 0x1220 && offsetof(EnergyRainWork, finished) == 0x54C8 ? 1 : -1];
#endif

/* The placement of a P8PObj as plain float arrays: stores through the P8Vec unions come out in another order. */
typedef struct {
    u8 pad00[0xC0];
    float rotation[4], translation[4], offset[4];
    u8 padF0[0x40];
} ParticlePlacement;

extern EnergyRainWork *g_scene_work;
extern P8PppMgr g_particle_mgr;
extern P8Targets g_targets;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_pos(int, void *, int);

#endif
