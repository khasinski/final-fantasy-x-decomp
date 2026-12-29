#ifndef FFX_COLOR_TRACK_H
#define FFX_COLOR_TRACK_H

#include "common.h"

/* A task builds a full-screen sprite packet in place, interpolating RGBA
 * after delay frames and holding the final color for hold more frames. */
typedef struct {
    u8 packet[0x80];
    u8 start[4], end[4];
    int delay, remaining, duration, hold;
    u8 blend, fix; /* GS ALPHA selector byte and fixed blend factor */
    u8 pad9A[6];
} ColorTrack;

#endif
