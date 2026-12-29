#ifndef OVERLAYS_TYPES_OVL9141S2_H
#define OVERLAYS_TYPES_OVL9141S2_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x34];
    u8 b34;             /* 0x34 */
} Ovl9141S2;

#endif
