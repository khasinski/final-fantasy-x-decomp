#ifndef FFX_09716_SCENE_H
#define FFX_09716_SCENE_H

#include "color_track.h"
#include "p8_types.h"

/* Work area of the scene in which a boss dies: its colors change, sparks fly and a shell of light covers it.
 * The field names are guessed from their use. */
typedef struct {
    u8 pad000[0x260];
    int w260;                   /* 0x260: only cleared */
    float yaw;                  /* 0x264: of the boss */
    int w268;                   /* 0x268: only cleared */
    int w26C;                   /* 0x26C: only cleared */
    P8Vec position;             /* 0x270: of the boss */
    ColorTrack flash;           /* 0x280 */
    u8 pad320[0x290];
    int w5B0;                   /* 0x5B0: only cleared */
    float shellScroll;          /* 0x5B4: 0 to 1, moves the texture of the shell */
    int shellInFrames;          /* 0x5B8: left until the shell is fully visible */
    int shellInDuration;        /* 0x5BC */
    int shellOutFrames;         /* 0x5C0: left until it is gone */
    int shellOutDuration;       /* 0x5C4 */
    int hsvFrames;              /* 0x5C8: left of the color change */
    u8 pad5CC[4];
    int finished;               /* 0x5D0 */
} BossHsvDeathWork;

#if defined(__R5900__)
typedef char BossHsvDeathWorkLayout[
    offsetof(BossHsvDeathWork, flash) == 0x280 && offsetof(BossHsvDeathWork, w5B0) == 0x5B0 &&
    offsetof(BossHsvDeathWork, finished) == 0x5D0 ? 1 : -1];
#endif

extern BossHsvDeathWork *g_scene_work;
extern P8PppMgr g_particle_mgr;

#endif
