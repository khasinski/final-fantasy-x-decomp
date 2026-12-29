#ifndef OVERLAYS_TYPES_MODELHDR_H
#define OVERLAYS_TYPES_MODELHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad0[4];
    s32 sub_off;
    s32 vtx_off;
    u8 padC[4];
    s16 count;
} ModelHdr;

#endif
