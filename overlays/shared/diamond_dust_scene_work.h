#ifndef FFX_09650_SCENE_H
#define FFX_09650_SCENE_H

#include "shared/draw/blur/blur_track.h"
#include "shared/color/color_track.h"
#include "ice_shard.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"

/* Work area of the short Diamond Dust scene. The long scene (09209) has the same layout up to yaw.
 * The field names are guessed from their use. */
typedef struct {
    P8PObj particles[8];    /* 0x0000 */
    P8Mtx casterMatrix;     /* 0x0980: the last row is the position */
    P8Vec casterRotation;   /* 0x09C0 */
    P8Vec casterPosition;   /* 0x09D0 */
    P8Vec origin;           /* 0x09E0: where the caster stands before the scene */
    P8Vec focus;            /* 0x09F0: middle of the targets, on the ground */
    IceShard shards[100];   /* 0x0A00 */
    ColorTrack flashes[2];  /* 0x5B40 */
    BlurTrack blurs[2];     /* 0x5C80 */
    u8 pad5CB8[0x68];
    P8Fade fades[2];        /* 0x5D20: dark, back to normal */
    u8 pad5DA0[0x4D0];
    P8Task *shardTask;      /* 0x6270 */
    P8Task *modelTask;      /* 0x6274: only cleared here, 09209 draws Shiva with it */
    float yaw;              /* 0x6278: of the caster */
    u8 pad627C[8];
    int damageDelay;        /* 0x6284: frames until the damage shows */
    u8 pad6288[4];
    int finished;           /* 0x628C */
} DiamondDustWork;

extern DiamondDustWork *g_scene_work;

#endif
