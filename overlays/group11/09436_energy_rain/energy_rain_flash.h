#ifndef OVERLAYS_TYPES_OVL09436WORK_H
#define OVERLAYS_TYPES_OVL09436WORK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xFF0];
    ColorTrack flash;
} Ovl09436Work;

#endif
