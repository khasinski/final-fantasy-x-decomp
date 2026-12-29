#ifndef OVERLAYS_TYPES_SUBHDR_H
#define OVERLAYS_TYPES_SUBHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 b0;
    s8 type;
    u16 n;
} SubHdr;

#endif
