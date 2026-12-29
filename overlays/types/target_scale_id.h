#ifndef OVERLAYS_TYPES_OVL9141S1_H
#define OVERLAYS_TYPES_OVL9141S1_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x40];
    u8 b40;             /* 0x40 */
} Ovl9141S1;

#endif
