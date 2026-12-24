#ifndef FFX_09632_SCENE_H
#define FFX_09632_SCENE_H

#include "blur_track.h"
#include "color_track.h"
#include "p8_effects.h"
#include "p8_types.h"

/* Particle object with plain vectors. With the unions of P8PObj (p8_types.h) the compiler keeps the stores in another
 * order in yojimbo_summon_portal_open_start. */
typedef struct {
    u8 pad00[0xC0];
    float rot[4];               /* 0xC0 */
    float trans[4];             /* 0xD0 */
    u8 padE0[0x50];
} DarkYojimboParticle;

/* Work area of the Dark Yojimbo summon: that of 09474 without Yuna and the dog. The field names are guessed from their
 * use. The last row of a matrix is the position. */
typedef struct {
    DarkYojimboParticle particles[9]; /* 0x000 */
    u8 padAB0[0x20];
    P8Mtx casterMatrix;         /* 0xAD0: target -1 */
    P8Mtx gateMatrix;           /* 0xB10: target 1 */
    u8 padB50[0x80];            /* the lights in 09474 */
    P8Vec casterRotation;       /* 0xBD0 */
    P8Vec casterPosition;       /* 0xBE0 */
    P8Vec gateRotation;         /* 0xBF0 */
    P8Vec gatePosition;         /* 0xC00 */
    P8Vec origin;               /* 0xC10: where the caster stands before the scene */
    ColorTrack flash;           /* 0xC20 */
    ColorTrack gateFlash;       /* 0xCC0: this and the blur are used in emitter_init.inc.c */
    BlurTrack blur;             /* 0xD60 */
    u8 padD7C[4];
    P8Fade fade;                /* 0xD80 */
    u8 padDC0[0x40];
    P8Task *petalsTask;         /* 0xE00 */
    P8Task *taskE04;            /* 0xE04: only cleared */
    float yaw;                  /* 0xE08: of the caster */
    int warpFrames;             /* 0xE0C */
    int warpPhase;              /* 0xE10 */
    int petalsFrames;           /* 0xE14 */
    u8 padE18[4];
    int finished;               /* 0xE1C */
} DarkYojimboWork;

#if defined(__R5900__)
typedef char DarkYojimboWorkLayout[
    offsetof(DarkYojimboWork, casterMatrix) == 0xAD0 && offsetof(DarkYojimboWork, origin) == 0xC10 &&
    offsetof(DarkYojimboWork, blur) == 0xD60 && offsetof(DarkYojimboWork, fade) == 0xD80 &&
    offsetof(DarkYojimboWork, finished) == 0xE1C ? 1 : -1];
#endif

extern DarkYojimboWork *g_scene_work;
extern P8PppMgr g_particle_mgr;

#endif
