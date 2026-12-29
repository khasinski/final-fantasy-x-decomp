#ifndef OVERLAYS_TYPES_PARTENT_H
#define OVERLAYS_TYPES_PARTENT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct PartEnt {
    float pos[4];      /* 0x00 */
    u8 pad10[0x18];
    int a28;           /* 0x28 */
    int a2c;           /* 0x2C */
    void *cb;          /* 0x30 */
    float f34;         /* 0x34 */
    u8 pad38[8];
    s16 s40;           /* 0x40 */
    u8 pad42[2];
    int col;           /* 0x44 */
    s16 s48;           /* 0x48 */
    s16 s4a;           /* 0x4A */
} PartEnt;

#endif
