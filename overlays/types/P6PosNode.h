#ifndef OVERLAYS_TYPES_P6POSNODE_H
#define OVERLAYS_TYPES_P6POSNODE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x20];
    struct { float x, y, z, w; } v; /* 0x20 */
    float off_x;            /* 0x30 */
    float off_y;            /* 0x34 */
    float off_z;            /* 0x38 */
    void *chr;              /* 0x3C */
    int bone;               /* 0x40 */
    u8 mode;                /* 0x44 */
} EgoPosNode;

#endif
