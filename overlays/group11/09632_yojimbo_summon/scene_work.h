#ifndef OVL_09632_SCENE_H
#define OVL_09632_SCENE_H

#include "shared/draw/blur/blur_track.h"
#include "shared/color/color_track.h"
#include "shared/particle/trail/model_trail.h"
#include "shared/sound/sound_and_fade.h"

/* Work memory of the Dark Yojimbo summon scene. group11/09474_yojimbo_summon/emitter_init.inc.c declares its own view of the part from 0xB10 on. */
typedef struct {
    FadeActor parts[9];         /* 0x000; the index is also the number of the particle: 0 and 1 petals, 8 portal */
    u8 padAB0[0x20];
    float casterMatrix[4][4];   /* 0xAD0 */
    float gateMatrix[4][4];     /* 0xB10 */
    u8 padB50[0x80];
    float casterRotation[4];    /* 0xBD0 */
    float casterPosition[4];    /* 0xBE0 */
    float gateRotation[4];      /* 0xBF0 */
    float gatePosition[4];      /* 0xC00 */
    float origin[4];            /* 0xC10; where the caster stood at the start */
    ColorTrack portalFlash;     /* 0xC20 */
    ColorTrack flash;           /* 0xCC0 */
    BlurTrack blur;             /* 0xD60 */
    u8 padD7C[4];
    P8Fade fade;                /* 0xD80 */
    u8 padDC0[0x40];
    P8Task *petalsTask;         /* 0xE00 */
    float unkE04;               /* only set to 0 */
    float yaw;                  /* 0xE08; of the caster */
    int warpGridFramesLeft;              /* 0xE0C; frames left of the fade of the warp grid */
    int warpGridPhase;              /* 0xE10; 0: fades in, 1: fades out, 2: finished */
    int petalsTimer;            /* 0xE14; frames until the next petals */
    u8 padE18[4];
    int finished;               /* 0xE1C */
} YojimboScene;

extern YojimboScene *g_scene_work;

#endif
