#ifndef FFX_09517_SCENE_H
#define FFX_09517_SCENE_H

#include "color_track.h"
#include "p8_effects.h"
#include "p8_types.h"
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
    u8 lights[0x270];       /* 0x390: light manager of effect_light_mgr_init */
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
