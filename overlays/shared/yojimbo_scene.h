#ifndef FFX_YOJIMBO_SCENE_H
#define FFX_YOJIMBO_SCENE_H

#include "shared/draw/blur/blur_track.h"
#include "shared/color/color_track.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"

/* Work area of the Yojimbo summon, long (09474) and short (09644). The field names are guessed from their use. */
typedef struct {
    P8PObj particles[9];        /* 0x000 */
    PartCallback lightCallbacks[5]; /* 0xAB0: part callbacks of the petals */
    u8 padAC4[0xC];
    P8Mtx yunaMatrix;           /* 0xAD0: the last row of each matrix is the position */
    P8Mtx casterMatrix;         /* 0xB10 */
    P8Mtx daigoroMatrix;        /* 0xB50 */
    P8Mtx gateMatrix;           /* 0xB90 */
    float lightPositions[4][4]; /* 0xBD0: point lights of the petals */
    float lightColors[4][4];    /* 0xC10 */
    P8Vec yunaRotation;         /* 0xC50 */
    P8Vec yunaPosition;         /* 0xC60 */
    P8Vec casterRotation;       /* 0xC70 */
    P8Vec casterPosition;       /* 0xC80 */
    P8Vec daigoroRotation;      /* 0xC90 */
    P8Vec daigoroPosition;      /* 0xCA0 */
    P8Vec gateRotation;         /* 0xCB0 */
    P8Vec gatePosition;         /* 0xCC0 */
    P8Vec origin;               /* 0xCD0: where Yuna stands before the scene */
    ColorTrack flash;           /* 0xCE0 */
    ColorTrack gateFlash;       /* 0xD80: this and the blur are used in emitter_init.inc.c */
    BlurTrack blur;             /* 0xE20 */
    u8 padE3C[4];
    P8Fade fade;                /* 0xE40 */
    u8 padE80[0x40];
    P8Task *petalsTask;         /* 0xEC0 */
    P8Task *yunaMdcTask;        /* 0xEC4 */
    float yaw;                  /* 0xEC8: of Yuna */
    int warpFrames;             /* 0xECC */
    int warpPhase;              /* 0xED0 */
    int petalsFrames;           /* 0xED4 */
    int yunaFadeFrames;         /* 0xED8 */
    int finished;               /* 0xEDC */
} YojimboWork;

#if defined(__R5900__)
typedef char YojimboWorkLayout[
    offsetof(YojimboWork, lightCallbacks) == 0xAB0 && offsetof(YojimboWork, origin) == 0xCD0 &&
    offsetof(YojimboWork, gateFlash) == 0xD80 && offsetof(YojimboWork, blur) == 0xE20 &&
    offsetof(YojimboWork, fade) == 0xE40 && offsetof(YojimboWork, yaw) == 0xEC8 ? 1 : -1];
#endif

extern YojimboWork *g_scene;
extern P8PppMgr g_particle_mgr;

extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);

#endif
