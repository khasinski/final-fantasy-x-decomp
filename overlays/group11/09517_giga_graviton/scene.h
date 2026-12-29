#ifndef FFX_09517_SCENE_H
#define FFX_09517_SCENE_H

#include "shared/color/color_track.h"
#include "shared/light/light_mgr.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_types.h"
#include "ffx/mdc_model.h"

/* A color of the shell that swells to a random peak and back */
typedef struct {
    int remaining;
    int duration;
    int twicePeak[4];
    int peak[4];
} ShellGlow;

/* Work area of the Giga-Graviton scene. The field names are guessed from their use. */
typedef struct {
    P8PObj sphere;          /* 0x000 */
    ColorTrack flash;       /* 0x130 */
    u8 pad1D0[0x140];
    P8Fade fades[2];        /* 0x310 */
    LightMgr lights;        /* 0x390 */
    ShellGlow glows[2];     /* 0x600 */
    float scroll[2];        /* 0x650: texture offsets of the shell */
    int shellFrames;        /* 0x658: before the shell fades */
    int fadeDuration;       /* 0x65C */
    int fadeFrames;         /* 0x660 */
    int finished;           /* 0x664 */
} GigaGravitonWork;

extern GigaGravitonWork *g_scene_work;
extern P8PppMgr g_particle_mgr;
extern MdcHdr *g_caster_mdc;

#endif
