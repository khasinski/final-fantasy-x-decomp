#ifndef FFX_ZOOM_BLUR_H
#define FFX_ZOOM_BLUR_H

#include "common.h"

/* Zoom blur of the whole screen around a point. The first 0xE0 bytes hold the GS packet. */
typedef struct {
    u8 pad00[0xF0], color[4], padF4[4];
    float start;
    float scale;
    float end;
    u8 pad104[12];
    int timer;
    u8 pad114[8];
    int target;         /* the centre: position of a character, -1 = the caster */
    int phase;          /* bone of it in modes 2 and 3 */
    s16 mode;
} Burst;

#endif
