#ifndef OVERLAYS_TYPES_OVLWORK_H
#define OVERLAYS_TYPES_OVLWORK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x518];
    int w518;
    int w51C;
    int w520;
    u8 pad524[0x0C];
} OvlWork;

#endif
