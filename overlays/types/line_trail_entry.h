#ifndef OVERLAYS_TYPES_RINGENT_H
#define OVERLAYS_TYPES_RINGENT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct RingEnt {
    u_long128 v0;      /* 0x00 */
    u_long128 v1;      /* 0x10 */
    void *tex;         /* 0x20 */
    int a24;           /* 0x24 */
    int a28;           /* 0x28 */
    int a2c;           /* 0x2C */
    int a30;           /* 0x30 */
    float f34;         /* 0x34 */
    u8 pad38[8];
} RingEnt;             /* 0x40 */

#endif
