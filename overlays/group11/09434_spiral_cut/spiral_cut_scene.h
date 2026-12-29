#ifndef FFX_09491_SCENE_H
#define FFX_09491_SCENE_H

#include "shared/color/color_track.h"
#include "shared/sound/hit_sound.h"
#include "shared/battle/effect_types.h"

/* Work area of the Spiral Cut scene under water. The field names are guessed from their use. */
typedef struct {
    P8PObj particles[5];    /* 0x000: 1 = hit, 3 = hit without the overdrive bonus */
    P8Vec origin;           /* 0x5F0: where the caster stands before the scene */
    P8Vec approach;         /* 0x600: in front of the target */
    P8Vec pathStart;        /* 0x610 */
    P8Vec pathEnd;          /* 0x620 */
    ColorTrack flash;       /* 0x630 */
    P8Fade fades[2];        /* 0x6D0: dark, back to normal */
    P8SoundFollower casterSound;  /* 0x750 */
    u8 pad7AC[4];
    P8HitSound hitSound;    /* 0x7B0 */
    float yaw;              /* 0x7F0: of the caster */
    int pathFrames;         /* 0x7F4 */
    int pathDuration;       /* 0x7F8 */
    int afterimage;         /* 0x7FC: -1 = none */
    int success;            /* 0x800: the overdrive input was in time */
    int finished;           /* 0x804 */
} SpiralCutWork;

extern SpiralCutWork *g_scene_work;
extern P8PppMgr g_mgr;

#endif
